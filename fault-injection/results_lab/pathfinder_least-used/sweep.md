# Pool-size sweep: pathfinder, critical function pathfinder_kernel (78.8% of instructions)

Pool order: least-used; compiler riscv-none-elf-gcc -Os

| Pool | Pool registers | Registers used | Stack ops (static) | Cycles | vs ref | Instructions | Result |
|---|---|---|---|---|---|---|---|
| ref | all | 14 | 0 | 129755 | +0.0% | 33548 | PASS |
| 0 | - | 6 | 30 | 232147 | +78.9% | 53766 | PASS |
| 1 | s5 | 7 | 29 | 182507 | +40.7% | 43820 | PASS |
| 2 | s5 s9 | 8 | 26 | 182106 | +40.3% | 43759 | PASS |
| 3 | s5 s9 s10 | 9 | 22 | 160543 | +23.7% | 39761 | PASS |
| 4 | s5 s9 s10 s4 | 10 | 20 | 160078 | +23.4% | 39668 | PASS |
| 5 | s5 s9 s10 s4 t2 | 11 | 16 | 159610 | +23.0% | 39575 | PASS |
| 6 | s5 s9 s10 s4 t2 s8 | 12 | 16 | 148616 | +14.5% | 37592 | PASS |
| 7 | s5 s9 s10 s4 t2 s8 s7 | 13 | 16 | 148431 | +14.4% | 37561 | PASS |
| 8 | s5 s9 s10 s4 t2 s8 s7 s3 | 14 | 16 | 130025 | +0.2% | 33597 | PASS |
| 9 | s5 s9 s10 s4 t2 s8 s7 s3 t1 | 15 | 14 | 129830 | +0.1% | 33564 | PASS |
| 10 | s5 s9 s10 s4 t2 s8 s7 s3 t1 s6 | 15 | 14 | 129830 | +0.1% | 33564 | PASS |
| 11 | s5 s9 s10 s4 t2 s8 s7 s3 t1 s6 t3 | 15 | 12 | 129820 | +0.1% | 33562 | PASS |
| 12 | s5 s9 s10 s4 t2 s8 s7 s3 t1 s6 t3 t4 | 15 | 10 | 129810 | +0.0% | 33560 | PASS |
