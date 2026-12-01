# RAT on NEORV32: register restriction, pool-size sweeps and fault injection

A framework to apply RAT (Register Allocation Technique, Gava, Reis and Ost) to programs running
on the [NEORV32](https://github.com/stnolting/neorv32) RISC-V soft-core, measure its cost, and
evaluate it with fault-injection campaigns in RTL simulation (GHDL) or on an FPGA board.

RAT recompiles the most-executed function of a program so that it may use only a small pool of
general-purpose registers. A bit flip in a register that holds no live value is harmless; the
cost is extra loads and stores when values no longer fit in the pool. Here the restriction uses
the standard `-ffixed-x<n>` option of GCC or Clang, applied to the critical source file only.
The RAT authors' modified Clang 12 (fastX allocator) is also supported, for comparison.

**Results of the board campaigns so far: [RESULTS.md](RESULTS.md).**

Tested with NEORV32 1.13.0.x, the xPack RISC-V GCC 13/14 toolchain, GHDL, and Vivado for the
board flow.

```
fault-injection/
  bench/<name>/        one folder per benchmark: bench.conf, bench.c, the critical source file
    mlp/               int8 MLP 196-32-10 on MNIST 14x14 (critical function mlp_forward)
    pathfinder/        Rodinia Pathfinder (pathfinder_kernel)
    matrix1/ jfdctint/ bsort/    TACLeBench WCET programs, original sources unchanged
    multiply/ dijkstra/ dhrystone/   stand-alone NEORV32 programs (legacy port, see section 2)
    cifar10/           CIFAR-10 CNN of the CMSIS-NN example (network of the RAT TNS 2023 paper)
  tools/
    rat_build.sh       build one benchmark; RAT flags apply to its critical file only
    app.mk             NEORV32 makefile wrapper (memory sizes, reserved RAM for the injector)
    bench.h            interface every benchmark implements
    rat_main.c         timing and correctness program (used by the sweeps)
    profile_trace.py   profile an instruction trace, choose the pool, print -ffixed-x flags
    regs_used.py       list the registers used in the compiled critical function
    sweep.py           pool-size sweep (build + simulate every pool size)
    uc_run.py          run a program in the Unicorn CPU emulator (long benchmarks, sweep --emulator)
    mem_report.py      memory use of every build in a sweep (code, stack frame, program size)
    fi_main.c          the fault injector (runs on the processor)
    fi_campaign.sh     build (and, in simulation, run) a campaign
    fi_parallel.sh     split a simulated campaign over several CPU cores
    fi_serial.py       capture a campaign from the board's UART
    fi_report.py       classes, failure rate, per-register failures, MWTF comparison
    fi_multi.sh        several campaigns (builds or benchmarks) in one image: one bitstream
    fi_split.py        cut a multi-campaign log into one log per campaign and report each
    share_ro.py        (fi_multi.sh) units of one benchmark share their read-only tables
    clang_images.sh    the campaigns again with the RAT authors' Clang/fastX (sweeps + images)
    legacy_shim.h      legacy programs: UART prints into a buffer, C library replacements
    legacy_bench.inc   legacy programs: bench_init/run/check around the original main()
  sim/
    rat_soc.vhd        NEORV32 with timer, watchdog, user mode, PMP and optional trace
    rat_tb.vhd         testbench: prints UART lines, stops at PASS/FAIL/DONE
    ghdl_sim.sh        simulate an image with GHDL
  results/, results_lab/   sweep results (tables, flags, disassembly)
  board_logs/              logs of the 3,100-run board campaigns
```

## 0. Setup

Requirements: Linux or WSL, `python3`, GHDL (`sudo apt install ghdl`), a RISC-V GCC toolchain
on the PATH (`riscv-none-elf-gcc`), and a NEORV32 source tree. Point `NV` at the NEORV32 folder:

```bash
export NV=/path/to/neorv32
cd fault-injection
```

Check one benchmark (about 30 s):

```bash
tools/rat_build.sh bench/pathfinder $NV "" image
sim/ghdl_sim.sh $NV bench/pathfinder/neorv32_imem_image.vhd /tmp/check
#  UART: BENCH pathfinder
#  UART: RESULT checksum 3516 cycles 129755 instructions 33548
#  UART: PASS
```

PASS means the output equals the result computed on the PC. For NEORV32 1.13.1 or newer, set
`EXTRA=-DUART_SETUP_4ARGS` (and `--extra` with `sweep.py`).

## 1. Pool-size sweep

```bash
python3 tools/sweep.py bench/pathfinder $NV                       # pool sizes 0..12
python3 tools/sweep.py bench/pathfinder $NV --order args-first    # spare argument registers, then t-registers
python3 tools/sweep.py bench/mlp $NV --pools 2,4,6,8
python3 tools/mem_report.py results/pathfinder_least-used         # memory use of every build
```

The sweep builds the reference, simulates it with the instruction trace, profiles it, then for
every pool size forbids the other registers with `-ffixed-x`, rebuilds, simulates and checks
PASS. Output: `results/<bench>_<order>/sweep.md`, `sweep.csv`, and per pool size
`pool<N>/flags.txt` and the kernel disassembly.

Pool orders:
- `least-used` (default): the registers least used in the whole reference run
- `args-first`: the free argument registers a<k>..a7, then t0..t6, then s-registers (the RISC-V
  counterpart of the low registers restricted in the original Arm work)

Never forbidden: zero, sp, gp, tp, ra, and a0..a<k-1> for a critical function with k arguments
(`KERNEL_ARGS` in `bench.conf`). "Does not compile" means the compiler cannot fit the function in
that pool.

## 2. Benchmarks

- `matrix1` (matrix multiplication), `jfdctint` (JPEG integer DCT) and `bsort` (bubble sort) from
  [TACLeBench](https://github.com/tacle/tacle-bench), sources unchanged. `kernel.c` includes the
  original program with `main` renamed; `expected.h` holds its output computed on the PC
  (`tools/tacle_expected.sh bench/<name>`).
- `pathfinder` from Rodinia 3.1 (single core).
- `mlp`: a 196-32-10 integer network on 14x14 MNIST images (int8 weights, 96.88% test accuracy).

- `multiply`, `dijkstra`, `dhrystone`: **legacy programs**, stand-alone NEORV32 programs that print
  their result and `Done_Done`. The original C file is `original.c`; `kernel.c` includes it with
  `main` renamed, so the RAT flags restrict every function of the program. `tools/legacy_shim.h`
  redirects its UART prints into a buffer and replaces the C library calls it makes (`malloc`,
  `free`, `snprintf`, string functions, `clock`) by copies compiled inside the critical file, so
  no instruction of the program runs without the RAT flags; `tools/legacy_bench.inc` compares the
  buffer with `LEGACY_EXPECTED` in `legacy.h`. See the `README.txt` in each folder.

  | Program | Expected output | Cycles per run | IMEM / DMEM |
  |---|---|---|---|
  | multiply (50x50 integer matrices) | `-413347274 Done_Done` | 3.73 M | 32 KB / 16 KB |
  | dijkstra (7-node graph) | `12: 0 3\|53: 1 6 4\|...\|41: 6 2 Done_Done` | 163 k | 32 KB / 8 KB |
  | dhrystone 2.1 (100 iterations) | `5,1,7,2,18,5,13,7,1 Done_Done` | 345 k | 32 KB / 16 KB |

- `cifar10`: the CIFAR-10 CNN of the CMSIS-NN 5.7.0 example (3 convolutions, 3 max-pools, 1 fully
  connected layer, int8), the network of the RAT TNS 2023 paper, with RAT on its first convolution
  (`arm_convolve_HWC_q7_RGB`) as in the paper. CMSIS-NN runs its plain C code (no Arm DSP
  instructions on RISC-V). One inference is 92 million instructions, about 480 million cycles:
  too long for GHDL, so its sweep runs in the Unicorn emulator
  (`python3 tools/sweep.py bench/cifar10 $NV --emulator`, after `pip install unicorn pyelftools`),
  which gives exact instruction counts, the register profile and PASS/FAIL, but no cycle counts.
  See `bench/cifar10/README.txt`.

  Programs that need an RTOS, interrupts or other peripherals (e.g. the Thread-Metric suite) are
  not suitable.

Each benchmark implements `bench_init`, `bench_run`, `bench_check` and `bench_checksum`
(`tools/bench.h`), so the same code serves the timing program and the fault injector.

## 3. Fault injection

`tools/fi_main.c` runs a whole campaign on the processor:

1. A fault-free reference run records the output, a hash of `.data`/`.bss` and the run time T
   in clock cycles, measured on the processor for each build (`FIBENCH <bench> cycles <T> ...`).
2. Run i draws register r (x1..x31, sp included), bit b and moment t from a hash of (seed, i):
   r = 1 + h1 mod 31, b = (h1 >> 8) mod 32, t = ((h2 mod 65536) x T) >> 16, so t takes 65,536
   evenly spread values in 0..T-1 (resolution T/65,536 cycles). The same seed gives the same
   faults in every build, at the same fraction of its run time.
3. One interrupt per run, no periodic timer: the CLINT compare register is set to `mtime + t`
   just before the critical function starts (`mtime` advances once per clock cycle, so t is in
   cycles from the function's start). The handler flips bit b of register r in the saved context,
   re-arms the timer as a timeout at 3T, and resumes the function.
4. The run is classified and printed as `FI <run> x<reg> <bit> <t> <class> <detail>`.

| Class   | Meaning |
|---------|---------|
| MASKED  | output correct (VANISH: memory and preserved registers identical to the fault-free run; ONA: they differ) |
| SDC     | silent data corruption: the program finishes with a wrong output (OMM) |
| TIMEOUT | no completion within 3x the fault-free time (HANG), or a stop on an exception (UT) |

Robustness:
- The critical function runs in RISC-V **user mode**; the PMP closes the injector's 1 KB area
  (bottom of data memory, reserved by `rat_build.sh`), the main stack and the peripherals to it.
  A stray store there stops the run with an exception (UT) instead of corrupting the injector.
- The campaign state is kept in that area with a checksum and a sealed backup, so a watchdog
  reset continues with the next run (`FIRESET <cause> at run <i>`).
- The watchdog is locked during the campaign; the UART configuration is restored after each run.

The processor needs these `neorv32_top` generics (set in `sim/rat_soc.vhd`; add them to the board
top level): `IO_CLINT_EN => true`, `IO_WDT_EN => true`, `RISCV_ISA_U => true`,
`PMP_NUM_REGIONS => 4`, `PMP_TOR_MODE_EN => true`. Without them the injector prints `FIERROR`.

**In simulation** (about 10,000 cycles per second: for checks and short campaigns):

```bash
tools/fi_campaign.sh bench/matrix1 $NV "" 40 results/fi/matrix1_ref sim
tools/fi_campaign.sh bench/matrix1 $NV "$(cat results/matrix1_least-used/pool6/flags.txt)" 40 results/fi/matrix1_lu6 sim
python3 tools/fi_report.py results/fi/matrix1_ref/fi.log results/fi/matrix1_lu6/fi.log
tools/fi_parallel.sh bench/matrix1 $NV "" 3100 6 results/fi/matrix1_ref3100     # 6 parts in parallel
```

**On an FPGA board** (3,100 runs in a few minutes):

1. Build the campaign program and copy it into the NEORV32 sources:
   ```bash
   tools/fi_campaign.sh bench/pathfinder $NV "" 3100 results/fi_board/pathfinder_ref board
   cp results/fi_board/pathfinder_ref/neorv32_imem_image.vhd $NV/rtl/core/
   ```
   Check that `results/fi_board/<name>/flags.txt` holds the intended flags (an empty file means a
   reference build).
2. Generate the bitstream (with incremental synthesis off, so the new image is used).
3. Start the capture before programming the board, then program it:
   ```bash
   python3 tools/fi_serial.py <serial port> pathfinder_ref.log    # e.g. /dev/ttyUSB0 or COMx
   ```
   The first line must read `FIBENCH <bench> cycles <T> runs 3100 seed 1 injector v13`; the
   script stops at `DONE`.
4. Repeat with the RAT flags, then compare: `python3 tools/fi_report.py ref.log rat.log`.

Use the same injector version for every campaign that is compared.

**Several campaigns in one bitstream.** The program image is part of the bitstream, so every
campaign would need its own synthesis. `tools/fi_multi.sh` puts several builds (units) in one
image and runs their campaigns one after the other:

```bash
tools/fi_multi.sh $NV 3100 results/fi_dijkstra board \
    ref=bench/dijkstra=- \
    lu6=bench/dijkstra=results/dijkstra_least-used/pool6/flags.txt \
    af6=bench/dijkstra=results/dijkstra_args-first/pool6/flags.txt
python3 tools/fi_split.py dijkstra.log results/fi_dijkstra      # after the capture
```

Each unit is `label=bench dir=flags file` (`-` for the reference); different benchmarks can share
one image. All symbols of a unit are renamed `u<k>_...`, so the units do not clash. Between two
units the injector resets the processor through the watchdog, so every unit starts from a
freshly booted program, as with its own bitstream. Each unit prints `FIUNIT <k> of <n> <label>`
before its FIBENCH line; `DONE` follows the last unit, so one capture records the whole series.
The script prints the IMEM and DMEM sizes the bitstream needs. Code addresses differ from a
single-campaign image, so fault-free run times can differ by a few hundred cycles: compare the
builds of one benchmark within the same image.

Replaying one fault (debugging): add `EXTRA="-DFI_REPLAY_REG=13 -DFI_REPLAY_BIT=8 -DFI_REPLAY_T=10994"`
to `fi_campaign.sh` and simulate with `--trace`.

### Where each part runs

| File | Runs on | Role |
|---|---|---|
| `tools/fi_main.c` | the NEORV32 | the injector: fault-free reference run, campaign loop, trap handler, bit flip, classification, recovery after resets, switch between units |
| `tools/bench.h`, `bench/<name>/bench.c` | the NEORV32 | `bench_init`, `bench_run`, `bench_check`: the interface each benchmark provides (restore inputs, run the critical function, compare the output) |
| `bench/<name>/kernel.c` (or the file named in `bench.conf`) | the NEORV32 | the critical function, the only file compiled with the RAT flags |
| `tools/legacy_shim.h`, `tools/legacy_bench.inc` | the NEORV32 | wrap a stand-alone program (its `main`) as a benchmark |
| `tools/fi_campaign.sh` | Linux / WSL | builds one campaign image (and runs it in simulation) |
| `tools/fi_multi.sh` | Linux / WSL | builds one image holding several campaigns (and runs it in simulation) |
| `tools/rat_build.sh`, `tools/app.mk` | Linux / WSL | compile the critical file with the RAT flags, link, reserve the 1 KB injector area |
| `sim/rat_soc.vhd`, `sim/rat_tb.vhd`, `sim/ghdl_sim.sh` | simulation | processor with timer, watchdog, user mode and PMP; testbench; GHDL run |
| `tools/fi_serial.py` | Windows / Linux | records the board's UART output to a log, stops at `DONE` |
| `tools/fi_report.py` | Linux / WSL | classes, failure rate with margin, per-register table, MWTF, fault-by-fault comparison |
| `tools/fi_split.py` | Linux / WSL | cuts a multi-campaign log into one log per unit and reports each |

Inside `fi_main.c`:

| Part | Role |
|---|---|
| `fi_call_kernel` (assembly) | saves the caller's registers, arms the timer, enters `bench_run` in user mode, returns through an `ecall` |
| `fi_trap_entry` (assembly) | saves x1..x31 to its own frame and stack in the injector area (trusts no register) |
| `fi_trap_c` | timer interrupt: flips the bit, arms the 3T timeout; second interrupt: HANG; exception: UT; `ecall` after a normal return: records the registers |
| `pick` | draws register, bit and time of run i from the seed |
| `pmp_setup` | user mode may only run the program and use `.data`, `.bss` and its own stack |
| `state_backup`, `finish_run` | campaign state with checksum and sealed backup, rebuilt after every run |
| `main` | reads the reset cause, resumes or starts a campaign, runs the loop, prints `FISUM` |

## 4. The RAT authors' compiler (Clang 12 with fastX)

See `../clang-12.0.1-rat`. Its fast allocator takes these options, each after `-mllvm`:

| Option | Meaning |
|---|---|
| `-regalloc=fastX` | use the RAT fast allocator |
| `-funcListf=f1,f2` | critical functions |
| `-regPoolGPf=X21,X25,...` | general-purpose pool, LLVM names X0..X31 |
| `-allFuncsf` | apply the pool to every function |

```bash
CLANG=/path/to/clang-12.0.1-rat/build/bin/clang
python3 tools/sweep.py bench/pathfinder $NV --cc $CLANG --opt=-O0 --style fastx   # fastX
python3 tools/sweep.py bench/pathfinder $NV --cc $CLANG --opt=-O0                 # -ffixed-x, same compiler
```

Write `--opt=-O0` with the `=` sign. At -O0 the frame pointer s0 is never forbidden. Fault-injection
campaigns take the same `CC`/`OPT` environment variables and flags.

**GCC and Clang comparison.** `tools/clang_images.sh $NV ~/rat_orig/build/bin/clang 3100` runs
the Clang sweeps in the emulator and builds the multi-campaign images with, per benchmark, the
Clang reference, fastX lu6 and af6 (`sweep.py --style fastx-file`: the authors' allocator on every
function of the critical file, the same scope as `-ffixed`) and Clang `-ffixed` lu6 (`--args 8`:
Clang refuses to forbid argument registers that calls need). Results:
[RESULTS.md](RESULTS.md#gcc-and-the-rat-authors-clang-compared).
