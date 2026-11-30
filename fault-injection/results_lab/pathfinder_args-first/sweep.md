# Pool-size sweep: pathfinder, critical function pathfinder_kernel (78.8% of instructions)

Pool order: args-first; compiler riscv-none-elf-gcc -Os

| Pool | Pool registers | Registers used | Stack ops (static) | Cycles | vs ref | Instructions | Result |
|---|---|---|---|---|---|---|---|
| ref | all | 14 | 0 | 129755 | +0.0% | 33548 | PASS |
| 0 | - | 6 | 30 | 232147 | +78.9% | 53766 | PASS |
| 1 | a5 | 7 | 24 | 192226 | +48.1% | 45801 | PASS |
| 2 | a5 a6 | 8 | 22 | 182086 | +40.3% | 43755 | PASS |
| 3 | a5 a6 a7 | 9 | 18 | 181616 | +40.0% | 43661 | PASS |
| 4 | a5 a6 a7 t0 | 10 | 12 | 160043 | +23.3% | 39661 | PASS |
| 5 | a5 a6 a7 t0 t1 | 11 | 8 | 159570 | +23.0% | 39567 | PASS |
| 6 | a5 a6 a7 t0 t1 t2 | 12 | 6 | 141117 | +8.8% | 35599 | PASS |
| 7 | a5 a6 a7 t0 t1 t2 t3 | 13 | 4 | 130113 | +0.3% | 33614 | PASS |
| 8 | a5 a6 a7 t0 t1 t2 t3 t4 | 14 | 2 | 129918 | +0.1% | 33581 | PASS |
| 9 | a5 a6 a7 t0 t1 t2 t3 t4 t5 | 14 | 0 | 129755 | +0.0% | 33548 | PASS |
| 10 | a5 a6 a7 t0 t1 t2 t3 t4 t5 t6 | 14 | 0 | 129755 | +0.0% | 33548 | PASS |
| 11 | a5 a6 a7 t0 t1 t2 t3 t4 t5 t6 s0 | 14 | 0 | 129755 | +0.0% | 33548 | PASS |
| 12 | a5 a6 a7 t0 t1 t2 t3 t4 t5 t6 s0 s1 | 14 | 0 | 129755 | +0.0% | 33548 | PASS |
