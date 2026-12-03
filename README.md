# RAT on NEORV32: register restriction with standard GCC on RISC-V

RAT (Register Allocation Technique) lowers the number of soft errors that reach a program by
compiling its most-executed code with only a small pool of processor registers. A bit flip in a
register that holds no live value is harmless, so fewer registers in use means fewer faults that
matter, at the price of extra loads and stores when values no longer fit in the pool.

This repository applies RAT to the [NEORV32](https://github.com/stnolting/neorv32) RISC-V
soft-core, with **standard GCC instead of a modified compiler**, and measures cost and benefit
with fault-injection campaigns on an FPGA.

| Folder | Content |
|---|---|
| [`fault-injection/`](fault-injection) | GCC RAT build flow, benchmarks, pool-size sweeps, the fault injector, analysis scripts, board logs |
| [`fault-injection/RESULTS.md`](fault-injection/RESULTS.md) | Results of the board campaigns so far |
| [`clang-12.0.1-rat/`](clang-12.0.1-rat) | The original authors' modified LLVM/Clang 12.0.1 (fastX allocator); binaries on the Releases page |

## 1. The original work

RAT was proposed by J. Gava, R. Reis and L. Ost (IFIP/IEEE VLSI-SoC 2020) and later applied to
neural-network inference on microcontrollers (IEEE Transactions on Nuclear Science, 2023).

- **Where it acts:** in the compiler's register allocator. The authors modified LLVM's allocators
  (for example `-regalloc=fastX`) so that the functions named in a list may use only the
  registers named in a pool; the rest of the program is compiled normally.
- **How the code is chosen:** the application is profiled and the most-executed functions are
  restricted (in the 2023 paper, the first convolution layer of a CIFAR-10 CNN built with CMSIS-NN).
- **Platforms and evaluation:** Arm processors (Cortex-M4, Cortex-M7, Cortex-A9, Cortex-A72), with
  fault injection in simulation and neutron-radiation experiments. On the Cortex-M devices the
  pool was a few low registers (for example R0 to R4).

Their compiler is in [`clang-12.0.1-rat/`](clang-12.0.1-rat), and this flow can also build with it
(`fault-injection/README.md`, section 4).

## 2. RAT with standard GCC (this work)

GCC and Clang already have an option that removes a register from the allocator:
`-ffixed-<reg>` ("treat the register as fixed: generated code never uses it"). Applied to one
source file only, it gives the restriction RAT needs, with an unmodified compiler.

| Step | What is done | Tool |
|---|---|---|
| A. Isolate | Put the critical function in its own source file (or compile the original file as the critical file); everything else is built normally | `bench/<name>/bench.conf` |
| B. Profile | Run the unrestricted program once and count, for every register x1..x31, how often it is read and written over the whole run, and which function executes most | `tools/profile_trace.py` (GHDL trace) or `tools/uc_run.py` (emulator) |
| C. Choose the pool | Order the candidate registers and keep the first N: **least-used** (fewest uses in the profile) or **args-first** (free argument registers, then t-registers, then s-registers: the RISC-V counterpart of Arm's low registers) | `tools/profile_trace.py` |
| D. Restrict | Compile the critical file with `-ffixed-x<n>` for every register not in the pool | `tools/rat_build.sh` |
| E. Check and measure | Rebuild, run, check the output, count cycles, stack operations and code size for every pool size | `tools/sweep.py`, `tools/mem_report.py` |

Registers that are never removed: `zero`, `sp`, `gp`, `tp`, `ra`, and the argument registers
`a0..a<k-1>` of a critical function with k arguments (the calling convention needs them; at -O0
also the frame pointer `s0`). A pool of N therefore means N registers on top of these.

Example (Pathfinder, pool of 6, least-used order):

```bash
python3 tools/sweep.py bench/pathfinder $NV --pools 6
cat results/pathfinder_least-used/pool6/flags.txt
# one -ffixed-x<n> for every register that is neither in the pool nor always available
```

**Original technique and GCC technique compared**

| | Original RAT (modified LLVM) | GCC RAT (this repository) |
|---|---|---|
| Compiler | Patched LLVM/Clang (fastX and other allocators) | Unmodified GCC (or Clang), option `-ffixed-x<n>` |
| Granularity | Per function (list of function names) | Per source file: the critical code is placed in its own file |
| Pool | Registers named directly (`-regPoolGPf=X21,X25,...`) | Complement given as forbidden registers; pool chosen from a profile |
| Code outside the pool | Not touched | Not touched |
| Calls from the critical code | Callees use all registers | Same |
| Availability | Needs the authors' build of one LLVM version | Any GCC/Clang release, any target with `-ffixed-` |
| Evaluated on | Arm Cortex-M/A, simulation and neutron beam | RISC-V NEORV32 on FPGA, run-time fault injection |

Effects observed with GCC:
- Fewer registers in use: in the restricted code, registers outside the pool never hold a value,
  so faults in them are masked (in Pathfinder, dijkstra and dhrystone, 1,500 to 2,200 faults in
  such registers caused between 0 and 15 failures per campaign).
- Cost: extra loads and stores when the pool is too small (from -1% to +40% run time at a pool of 6,
  depending on the program); sometimes a gain, because fewer callee-saved registers have to be
  saved and restored (dhrystone runs about 1% faster).
- What RAT cannot protect: `sp`, `gp` and `ra` are used everywhere and fail on most hits.

## 3. Fault injection

A run-time, software-implemented injector (`fault-injection/tools/fi_main.c`) runs on the
processor itself: one single-bit flip per run, in one of x1..x31, at a random cycle of the
program's run, through a timer interrupt; the run is classified as masked, silent data
corruption (SDC) or timeout. The program runs in RISC-V user mode with memory protection, so the
injector survives faulty runs; 3,100 runs per build give failure rates within ±1.8 points.
Several builds can share one bitstream (`tools/fi_multi.sh`). Details:
[`fault-injection/README.md`](fault-injection/README.md), section 3.

## 4. Results so far

Board campaigns (PYNQ-ZU, NEORV32 1.13.0.4, GCC 13.2 -Os, 3,100 runs per build): full table in
[`fault-injection/RESULTS.md`](fault-injection/RESULTS.md).

| Benchmark | Failure rate, ref → pool of 6 | Run time | MWTF vs ref |
|---|---|---|---|
| matrix1 (TACLeBench) | 39.9% → 34.3-36.3% | +18% | 0.93-0.99 |
| Pathfinder (Rodinia) | 45.7% → 37.0-39.7% | +9% to +14% | 1.00-1.14 |
| MLP 196-32-10 (MNIST) | 46.5% → 28.9-29.7% | +40% | 1.12-1.15 |
| dijkstra | 19.0% → 13.1-14.0% | +4% to +12% | 1.21-1.39 |
| dhrystone | 21.3% → 14.0-14.7% | -1% | 1.47-1.54 |
| CIFAR-10 CNN (TNS 2023 network), RAT on conv. 1 | 51.3% → 46.6-47.5% * | +1% | 1.07-1.09 * |

MWTF (mean work to failure) above 1 means the RAT build completes more work between two
failures, once its longer run time is taken into account. The same campaigns with the RAT authors' Clang
12 and fastX allocator (`RESULTS.md`): fastX lowers the failure rate the most but doubles or
triples the run time; Clang with `-ffixed`, the mechanism used here, reaches a similar gain at
almost no cost; across compilers the best builds are Clang's for the restricted kernels and GCC's
for the whole-program benchmarks. \* CIFAR-10: corrected for an effect of
the image layout on register gp, see [`RESULTS.md`](fault-injection/RESULTS.md).

Start with [`fault-injection/README.md`](fault-injection/README.md).
