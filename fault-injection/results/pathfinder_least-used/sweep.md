# Pool-size sweep: pathfinder, critical function pathfinder_kernel (78.7% of instructions)

Pool order: least-used; compiler riscv-none-elf-gcc -Os

| Pool | Pool registers | Registers used | Stack ops (static) | Cycles | vs ref | Instructions | Result |
|---|---|---|---|---|---|---|---|
| ref | all | 14 | 0 | 129755 | +0.0% | 33548 | PASS |
| 0 | - | 6 | 28 | 235805 | +81.7% | 55688 | PASS |
| 1 | s11 | 7 | 29 | 182655 | +40.8% | 43849 | PASS |
| 2 | s11 s7 | 8 | 26 | 182168 | +40.4% | 43790 | PASS |
| 3 | s11 s7 s8 | 9 | 22 | 160543 | +23.7% | 39761 | PASS |
| 4 | s11 s7 s8 s9 | 10 | 20 | 160078 | +23.4% | 39668 | PASS |
| 5 | s11 s7 s8 s9 t2 | 11 | 16 | 159610 | +23.0% | 39575 | PASS |
| 6 | s11 s7 s8 s9 t2 s6 | 12 | 16 | 148616 | +14.5% | 37592 | PASS |
| 7 | s11 s7 s8 s9 t2 s6 s5 | 13 | 16 | 148431 | +14.4% | 37561 | PASS |
| 8 | s11 s7 s8 s9 t2 s6 s5 s3 | 14 | 16 | 130025 | +0.2% | 33597 | PASS |
| 10 | s11 s7 s8 s9 t2 s6 s5 s3 t1 s4 | 15 | 14 | 129830 | +0.1% | 33564 | PASS |
| 12 | s11 s7 s8 s9 t2 s6 s5 s3 t1 s4 t3 t4 | 15 | 10 | 129810 | +0.0% | 33560 | PASS |
