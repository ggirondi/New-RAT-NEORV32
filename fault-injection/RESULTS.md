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

- **Failure rate** = SDC + Timeout over the runs in which the fault was injected (a few runs end
  before their injection time and are not counted). Error margin at 95%: ±1.8 points per build.
- **MWTF vs ref** = (failure rate × run time) of ref ÷ (failure rate × run time) of the build.
  Above 1, the RAT build completes more work between two failures.
- **fail→ok / ok→fail**: the same fault, outcome in ref versus outcome in the build.
- Critical code restricted by RAT: `matrix1_main` (matrix1), `pathfinder_kernel` (Pathfinder),
  `mlp_forward` (MLP); for dijkstra and dhrystone the whole program (legacy port, see
  [README.md](README.md#2-benchmarks)).
- dijkstra and dhrystone ran as six campaigns in one image (`tools/fi_multi.sh`): compare builds
  of the same benchmark with each other.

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
- sp, gp and ra are never restricted and fail on most hits in every build: they set a floor of
  about 8-9 points in dijkstra and dhrystone, under which RAT alone cannot go.
- dhrystone prints values that do not depend on its large array, so faults that only corrupt the
  array are not seen: its SDC rate is a lower bound.
