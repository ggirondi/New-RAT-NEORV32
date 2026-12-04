# Results so far

Fault-injection campaigns on the board: NEORV32 1.13.0.4 on a PYNQ-ZU (Zynq UltraScale+), program
compiled with xPack RISC-V GCC 13.2 at -Os, 3,100 runs per build, seed 1 (the same faults in every
build), injector v12 (matrix1) or v13 (all others). The method is described in
[README.md](README.md#3-fault-injection); the raw logs are in [board_logs/](board_logs).

Builds:
- **ref**: no restriction.
- **lu6 / lu8**: the critical code may use only 6 (8) general-purpose registers, the ones least
  used by the reference run; the others are forbidden with `-ffixed-x<n>`.
- **af6**: pool of 6 taken from the free argument registers first, then t-registers
  (closest to the low registers of the original Arm work).

| Benchmark | Build | Fault-free cycles | Run time vs ref | Injections | Masked | SDC | Timeout | Failure rate | MWTF vs ref | fail→ok / ok→fail |
|---|---|---|---|---|---|---|---|---|---|---|
| matrix1 | ref | 32,066 |  | 2992 | 60.1% | 7.0% | 32.9% | **39.9%** | 1 |  |
| matrix1 | lu6 | 37,765 | +17.8% | 3005 | 65.7% | 5.8% | 28.6% | **34.3%** | 0.99 | 677 / 514 |
| matrix1 | af6 | 37,725 | +17.6% | 3005 | 63.7% | 7.5% | 28.9% | **36.3%** | 0.93 | 330 / 228 |
| matrix1 | lu8 | 32,660 | +1.9% | 2993 | 60.4% | 7.1% | 32.4% | **39.6%** | 0.99 | 692 / 682 |
| pathfinder | ref | 131,026 |  | 3076 | 54.3% | 12.3% | 33.4% | **45.7%** | 1 |  |
| pathfinder | lu6 | 149,887 | +14.4% | 3080 | 60.3% | 11.6% | 28.1% | **39.7%** | 1.00 | 590 / 408 |
| pathfinder | af6 | 142,388 | +8.7% | 3077 | 63.0% | 10.1% | 26.8% | **37.0%** | 1.14 | 358 / 90 |
| mlp | ref | 194,447 |  | 3084 | 53.5% | 10.6% | 35.9% | **46.5%** | 1 |  |
| mlp | lu6 | 271,436 | +39.6% | 3092 | 71.1% | 6.1% | 22.8% | **28.9%** | 1.15 | 987 / 445 |
| mlp | af6 | 271,386 | +39.6% | 3092 | 70.3% | 5.6% | 24.1% | **29.7%** | 1.12 | 535 / 15 |
| dijkstra | ref | 162,095 |  | 3083 | 81.0% | 5.4% | 13.6% | **19.0%** | 1 |  |
| dijkstra | lu6 | 181,021 | +11.7% | 3083 | 86.0% | 2.8% | 11.3% | **14.0%** | 1.21 | 353 / 201 |
| dijkstra | af6 | 169,002 | +4.3% | 3083 | 86.9% | 1.6% | 11.6% | **13.1%** | 1.39 | 266 / 86 |
| dhrystone | ref | 346,561 |  | 3092 | 78.7% | 0.5% | 20.9% | **21.3%** | 1 |  |
| dhrystone | lu6 | 343,675 | -0.8% | 3092 | 85.3% | 0.4% | 14.3% | **14.7%** | 1.47 | 384 / 178 |
| dhrystone | af6 | 342,268 | -1.2% | 3092 | 86.0% | 0.3% | 13.7% | **14.0%** | 1.54 | 275 / 49 |
| CIFAR-10 CNN | ref | 516,038,832 | | 3100 | 47.2% | 13.3% | 39.5% | **52.8%** | 1 | |
| CIFAR-10 CNN | lu6 | 521,470,924 | +1.1% | 3100 | 54.8% | 12.1% | 33.1% | **45.2%** | 1.16 * | 474 / 238 |
| CIFAR-10 CNN | af6 | 521,470,884 | +1.1% | 3100 | 54.0% | 12.6% | 33.4% | **46.0%** | 1.13 * | 467 / 258 |

\* CIFAR-10: these raw figures overstate the gain, see the note below; corrected MWTF 1.09 (lu6)
and 1.07 (af6).

**CIFAR-10, correction for register gp.** The three builds ran in one image. RISC-V code reaches
small global variables relative to gp, but only those within 2 KB of the address gp points to;
in this image only the first build's variables (the network outputs) landed there. So the
reference build used gp and the lu6 and af6 builds did not, an effect of the image layout, not
of RAT: faults in gp failed 96 times out of 96 in ref and 0 out of 96 in lu6 and af6. With the
96 faults in gp left out of all three builds:

| Build | Injections | SDC | Timeout | Failure rate | MWTF vs ref | fail→ok / ok→fail |
|---|---|---|---|---|---|---|
| ref | 3004 | 12.2% | 39.1% | **51.3%** | 1 | |
| lu6 | 3004 | 12.5% | 34.2% | **46.6%** | 1.09 | 378 / 238 |
| af6 | 3004 | 13.0% | 34.5% | **47.5%** | 1.07 | 371 / 258 |

(The dijkstra and dhrystone image is not affected: gp failed on almost every hit in all six
builds.)

- **Failure rate** = SDC + Timeout over the runs in which the fault was injected (a few runs end
  before their injection time and are not counted). Error margin at 95%: ±1.8 points per build.
- **MWTF vs ref** = (failure rate × run time) of ref ÷ (failure rate × run time) of the build.
  Above 1, the RAT build completes more work between two failures.
- **fail→ok / ok→fail**: the same fault, outcome in ref versus outcome in the build.
- Critical code restricted by RAT: `matrix1_main` (matrix1), `pathfinder_kernel` (Pathfinder),
  `mlp_forward` (MLP), `arm_convolve_HWC_q7_RGB` (CIFAR-10: the first convolution layer, as in
  the RAT TNS 2023 paper); for dijkstra and dhrystone the whole program (legacy port, see
  [README.md](README.md#2-benchmarks)). Faults are always injected over the whole run.
- dijkstra and dhrystone ran as six campaigns in one image, CIFAR-10 as three in another
  (`tools/fi_multi.sh`): compare builds of the same benchmark with each other.
- CIFAR-10: the CNN of the CMSIS-NN 5.7.0 example (the network of the TNS 2023 paper), one
  inference of the example image per run (about 4.1 s at 125 MHz); a campaign of 3,100 runs takes
  about 3 hours.

## GCC and the RAT authors' Clang compared

The same benchmarks rebuilt with the RAT authors' modified Clang 12 (`clang-12.0.1-rat/`), critical
file at -Os like the GCC builds (the rest of the program is always built with GCC):
- **Clang ref**: Clang, no restriction (the reference for the Clang builds).
- **fastX lu6 / af6 / lu8**: the authors' allocator (`-mllvm -regalloc=fastX -mllvm -allFuncsf
  -mllvm -regPoolGPf=...`) on every function of the critical file, pool of 6 (or 8), least-used or
  args-first order from a profile of the Clang reference. For dijkstra, fastX cannot allocate an
  args-first pool smaller than 8 (the compiler stops with "ran out of registers").
- **-ffixed lu6**: Clang with `-ffixed-x<n>`, the GCC mechanism, pool of 6. For dijkstra,
  dhrystone and multiply, Clang refuses to forbid argument registers that calls inside the file
  need, so a0..a7 stay available there (GCC's lu6 builds of these programs could forbid them).

The Clang builds ran as five multi-campaign images (CIFAR-10 in its own, with a larger
Pblock: it needs 48 block-RAM tiles) linked without GP relaxation (no build uses
gp), so **all rows leave out the faults in gp** (in the GCC campaigns gp failed on almost every
hit). Same seed and 3,100 runs per build. The GCC multiply
campaign ran in its own image, also without GP relaxation.

| Benchmark | Compiler | Build | Fault-free cycles | Run time vs ref | Injections | SDC | Timeout | Failure rate | MWTF vs own ref | fail→ok / ok→fail |
|---|---|---|---|---|---|---|---|---|---|---|
| matrix1 | GCC 13.2 | ref | 32,066 |  | 2898 | 7.1% | 31.0% | **38.1%** | 1 |  |
| matrix1 | GCC 13.2 | lu6 | 37,765 | +17.8% | 2910 | 5.8% | 26.5% | **32.3%** | 1.00 | 677 / 513 |
| matrix1 | GCC 13.2 | af6 | 37,725 | +17.6% | 2910 | 7.6% | 26.8% | **34.4%** | 0.94 | 330 / 227 |
| matrix1 | GCC 13.2 | lu8 | 32,660 | +1.9% | 2898 | 7.2% | 30.5% | **37.8%** | 0.99 | 692 / 682 |
| matrix1 | Clang 12 | ref | 37,297 |  | 2908 | 10.5% | 26.9% | **37.4%** | 1 |  |
| matrix1 | Clang 12 | fastX lu6 | 83,241 | +123.2% | 2958 | 3.2% | 11.2% | **14.4%** | 1.17 | 998 / 330 |
| matrix1 | Clang 12 | fastX af6 | 83,211 | +123.1% | 2958 | 3.5% | 11.5% | **15.0%** | 1.11 | 767 / 118 |
| matrix1 | Clang 12 | fastX lu8 | 83,231 | +123.2% | 2958 | 3.0% | 11.6% | **14.6%** | 1.15 | 921 / 257 |
| matrix1 | Clang 12 | -ffixed lu6 | 37,694 | +1.1% | 2908 | 9.4% | 18.3% | **27.7%** | 1.34 | 817 / 534 |
| pathfinder | GCC 13.2 | ref | 131,026 |  | 2980 | 11.9% | 32.0% | **43.9%** | 1 |  |
| pathfinder | GCC 13.2 | lu6 | 149,887 | +14.4% | 2984 | 11.2% | 26.6% | **37.8%** | 1.02 | 590 / 408 |
| pathfinder | GCC 13.2 | af6 | 142,388 | +8.7% | 2981 | 9.7% | 25.3% | **34.9%** | 1.16 | 358 / 90 |
| pathfinder | Clang 12 | ref | 126,749 |  | 2978 | 11.1% | 32.9% | **44.0%** | 1 |  |
| pathfinder | Clang 12 | fastX lu6 | 388,539 | +206.5% | 2997 | 1.3% | 8.2% | **9.5%** | 1.50 | 1117 / 89 |
| pathfinder | Clang 12 | fastX af6 | 388,479 | +206.5% | 2997 | 1.3% | 9.0% | **10.4%** | 1.38 | 1020 / 17 |
| pathfinder | Clang 12 | -ffixed lu6 | 127,724 | +0.8% | 2979 | 9.6% | 22.1% | **31.7%** | 1.38 | 776 / 408 |
| mlp | GCC 13.2 | ref | 194,447 |  | 2988 | 11.0% | 34.6% | **45.6%** | 1 |  |
| mlp | GCC 13.2 | lu6 | 271,436 | +39.6% | 2996 | 6.3% | 21.1% | **27.4%** | 1.19 | 987 / 445 |
| mlp | GCC 13.2 | af6 | 271,386 | +39.6% | 2996 | 5.8% | 22.4% | **28.2%** | 1.16 | 535 / 15 |
| mlp | Clang 12 | ref | 194,812 |  | 2988 | 12.6% | 27.2% | **39.7%** | 1 |  |
| mlp | Clang 12 | fastX lu6 | 428,917 | +120.2% | 2997 | 2.2% | 9.0% | **11.2%** | 1.61 | 992 / 139 |
| mlp | Clang 12 | fastX af6 | 428,887 | +120.2% | 2997 | 2.5% | 9.1% | **11.7%** | 1.55 | 870 / 30 |
| mlp | Clang 12 | -ffixed lu6 | 195,462 | +0.3% | 2988 | 8.0% | 14.6% | **22.6%** | 1.75 | 882 / 371 |
| dijkstra | GCC 13.2 | ref | 162,095 |  | 2987 | 5.3% | 11.1% | **16.4%** | 1 |  |
| dijkstra | GCC 13.2 | lu6 | 181,021 | +11.7% | 2987 | 2.6% | 8.7% | **11.3%** | 1.30 | 352 / 200 |
| dijkstra | GCC 13.2 | af6 | 169,002 | +4.3% | 2987 | 1.3% | 9.0% | **10.3%** | 1.52 | 266 / 85 |
| dijkstra | Clang 12 | ref | 152,792 |  | 2984 | 2.9% | 22.5% | **25.4%** | 1 |  |
| dijkstra | Clang 12 | fastX lu6 | 286,091 | +87.2% | 2996 | 0.6% | 7.4% | **8.0%** | 1.70 | 610 / 91 |
| dijkstra | Clang 12 | fastX af6 (pool 8) | 281,324 | +84.1% | 2996 | 0.6% | 8.6% | **9.2%** | 1.50 | 584 / 101 |
| dijkstra | Clang 12 | -ffixed lu6 | 152,969 | +0.1% | 2984 | 1.7% | 14.1% | **15.8%** | 1.61 | 522 / 234 |
| dhrystone | GCC 13.2 | ref | 346,561 |  | 2996 | 0.4% | 18.4% | **18.8%** | 1 |  |
| dhrystone | GCC 13.2 | lu6 | 343,675 | -0.8% | 2996 | 0.4% | 11.5% | **11.9%** | 1.59 | 384 / 178 |
| dhrystone | GCC 13.2 | af6 | 342,268 | -1.2% | 2996 | 0.3% | 11.0% | **11.3%** | 1.69 | 275 / 49 |
| dhrystone | Clang 12 | ref | 295,980 |  | 2996 | 2.4% | 23.9% | **26.3%** | 1 |  |
| dhrystone | Clang 12 | fastX lu6 | 603,750 | +104.0% | 3000 | 0.2% | 7.1% | **7.3%** | 1.78 | 683 / 112 |
| dhrystone | Clang 12 | fastX af6 | 601,526 | +103.2% | 3000 | 0.2% | 8.3% | **8.5%** | 1.53 | 614 / 79 |
| dhrystone | Clang 12 | -ffixed lu6 | 294,615 | -0.5% | 2996 | 0.4% | 14.8% | **15.3%** | 1.73 | 493 / 161 |
| multiply | GCC 13.2 | ref | 3,726,425 |  | 3004 | 17.5% | 29.9% | **47.3%** | 1 |  |
| multiply | GCC 13.2 | lu6 | 9,063,543 | +143.2% | 3004 | 5.0% | 15.1% | **20.1%** | 0.97 | 1227 / 409 |
| multiply | GCC 13.2 | af6 | 9,063,489 | +143.2% | 3004 | 5.8% | 15.7% | **21.5%** | 0.91 | 787 / 11 |
| multiply | Clang 12 | ref | 3,768,245 |  | 3004 | 18.8% | 33.8% | **52.6%** | 1 |  |
| multiply | Clang 12 | fastX lu6 | 9,072,303 | +140.8% | 3004 | 4.0% | 10.6% | **14.6%** | 1.49 | 1385 / 245 |
| multiply | Clang 12 | fastX af6 | 9,072,249 | +140.8% | 3004 | 4.5% | 11.1% | **15.6%** | 1.40 | 1120 / 10 |
| multiply | Clang 12 | -ffixed lu6 | 3,768,315 | +0.0% | 3004 | 18.2% | 31.2% | **49.4%** | 1.06 | 718 / 622 |
| CIFAR-10 CNN | GCC 13.2 | ref | 516,038,832 |  | 3004 | 12.2% | 39.1% | **51.3%** | 1 |  |
| CIFAR-10 CNN | GCC 13.2 | lu6 | 521,470,924 | +1.1% | 3004 | 12.5% | 34.2% | **46.6%** | 1.09 | 378 / 238 |
| CIFAR-10 CNN | GCC 13.2 | af6 | 521,470,884 | +1.1% | 3004 | 13.0% | 34.5% | **47.5%** | 1.07 | 371 / 258 |
| CIFAR-10 CNN | Clang 12 | ref | 524,900,274 |  | 3004 | 12.7% | 38.0% | **50.8%** | 1 |  |
| CIFAR-10 CNN | Clang 12 | fastX lu6 | 696,954,076 | +32.8% | 3004 | 9.8% | 27.3% | **37.1%** | 1.03 | 695 / 283 |
| CIFAR-10 CNN | Clang 12 | fastX af6 | 696,954,046 | +32.8% | 3004 | 10.0% | 26.9% | **36.9%** | 1.04 | 697 / 280 |
| CIFAR-10 CNN | Clang 12 | -ffixed lu6 | 539,003,589 | +2.7% | 3004 | 12.2% | 35.3% | **47.4%** | 1.04 | 422 / 321 |
MWTF relative to the **GCC** reference: the work done between two failures, compared across
compilers (above 1 = better than the unrestricted GCC build):

| Benchmark | GCC lu6 | GCC af6 | Clang ref | Clang fastX lu6 | Clang fastX af6 | Clang -ffixed lu6 |
|---|---|---|---|---|---|---|
| matrix1 | 1.00 | 0.94 | 0.88 | 1.02 | 0.98 | **1.17** |
| Pathfinder | 1.02 | 1.16 | 1.03 | **1.55** | 1.43 | 1.42 |
| MLP | 1.19 | 1.16 | 1.15 | 1.84 | 1.77 | **2.00** |
| dijkstra | 1.30 | **1.52** | 0.68 | 1.16 | 1.03 (pool 8) | 1.10 |
| dhrystone | 1.59 | **1.69** | 0.84 | 1.49 | 1.28 | 1.45 |
| multiply | 0.97 | 0.91 | 0.89 | **1.33** | 1.25 | 0.95 |
| CIFAR-10 CNN (RAT on conv. 1) | **1.09** | 1.07 | 0.99 | 1.02 | 1.03 | 1.04 |

What the comparison shows:
- **fastX lowers the failure rate the most** (to 7-16% in every benchmark) but costs +84% to
  +207% in run time. The cost comes from the fast allocator itself, which keeps values in memory
  between basic blocks: in the emulator a pool of 26 registers costs about as much as a pool of 6.
  Its MWTF against the Clang reference is 1.11-1.78.
- **Clang with `-ffixed` costs almost nothing** (-0.5% to +1.1%) and reaches MWTF 1.06-1.75 against
  its own reference: the GCC mechanism works at least as well in Clang as the original allocator,
  without the slowdown, except for multiply (1.06 against 1.40-1.49).
- **GCC's `-ffixed` builds are slower than Clang's** for the same pool (matrix1 +18%, MLP +40%,
  multiply +143%, against about +1%): Clang's register allocator copes better with a reduced
  register set (for multiply, Clang also keeps a0..a7, see above).
- **CIFAR-10** (RAT on the first convolution, as in the TNS 2023 paper): fastX costs +33% in run
  time, close to the 32% the authors reported, and lowers the failure rate from 50.8% to 37%
  (SDC from 12.7% to 9.8%); the slowdown leaves an MWTF of only 1.03-1.04, and every build stays
  within 1.02-1.09 of the GCC reference: restricting one layer of four limits the gain whatever
  the compiler or allocator.
- **Across compilers**, Clang builds are best for the restricted kernels (Pathfinder, MLP,
  matrix1: up to 2.00 times the work between failures of the GCC reference), GCC builds are best
  for the whole-program benchmarks dijkstra and dhrystone, where the Clang reference code itself
  fails more often (25-26% against 16-19%). multiply is the one case where only fastX pays off
  (1.33): its matrix product needs more registers than a pool of 6, and neither `-ffixed` build
  gains enough to cover its cost.

## Observations

- Restricting the registers lowers the failure rate in every case; whether it pays off once the
  longer run time is accounted for (MWTF) depends on the program.
- matrix1: a pool of 6 costs about 18% in run time for a failure rate 4-6 points lower, a pool of 8
  costs 2% and changes nothing: MWTF stays at or below 1.
- Pathfinder and MLP: MWTF 1.00-1.15. MLP gains most in failure rate (46.5% to about 29%) but runs
  40% longer.
- dijkstra and dhrystone: MWTF 1.21-1.54. Here the whole program is restricted, so a forbidden
  register is never used during the run; registers RAT removed took about 2,060 faults per af6
  build and caused 1 (dijkstra) and 2 (dhrystone) failures. dhrystone even runs about 1% faster:
  with fewer registers in use, its many short functions save and restore fewer callee-saved
  registers.
- CIFAR-10: RAT on the first convolution costs only 1.1% in run time and lowers the failure rate
  by 4-5 points (corrected figures), all of it in timeouts; MWTF 1.07-1.09. The restricted layer
  is about half of the inference, and the other layers stay unprotected, which limits the gain.
- sp, gp and ra are never restricted and fail on most hits in every build: they set a floor of
  about 8-9 points in dijkstra and dhrystone, under which RAT alone cannot go.
- dhrystone prints values that do not depend on its large array, so faults that only corrupt the
  array are not seen: its SDC rate is a lower bound.
