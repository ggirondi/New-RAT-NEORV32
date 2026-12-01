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
