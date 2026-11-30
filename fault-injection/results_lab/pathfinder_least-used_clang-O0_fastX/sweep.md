# Pool-size sweep: pathfinder, critical function pathfinder_kernel (93.8% of instructions)

Pool order: least-used; compiler clang-12.0.1-rat/build/bin/clang -O0

| Pool | Pool registers | Registers used | Stack ops (static) | Cycles | vs ref | Instructions | Result |
|---|---|---|---|---|---|---|---|
| ref | all | 8 | 4 | 650747 | +0.0% | 139180 | PASS |
| 1 | s5 |  |  | does not compile | | | |
| 2 | s5 s9 | 10 | 8 | 749389 | +15.2% | 158912 | PASS |
| 3 | s5 s9 s10 | 11 | 10 | 650809 | +0.0% | 139196 | PASS |
| 4 | s5 s9 s10 a7 | 12 | 10 | 650799 | +0.0% | 139194 | PASS |
| 5 | s5 s9 s10 a7 t3 | 13 | 10 | 650789 | +0.0% | 139192 | PASS |
| 6 | s5 s9 s10 a7 t3 t4 | 13 | 8 | 650779 | +0.0% | 139190 | PASS |
| 7 | s5 s9 s10 a7 t3 t4 t5 | 13 | 6 | 650769 | +0.0% | 139188 | PASS |
| 8 | s5 s9 s10 a7 t3 t4 t5 t6 | 13 | 4 | 650759 | +0.0% | 139186 | PASS |
| 9 | s5 s9 s10 a7 t3 t4 t5 t6 s4 | 13 | 4 | 650759 | +0.0% | 139186 | PASS |
| 10 | s5 s9 s10 a7 t3 t4 t5 t6 s4 t2 | 13 | 4 | 650759 | +0.0% | 139186 | PASS |
| 11 | s5 s9 s10 a7 t3 t4 t5 t6 s4 t2 t1 | 13 | 4 | 650759 | +0.0% | 139186 | PASS |
| 12 | s5 s9 s10 a7 t3 t4 t5 t6 s4 t2 t1 t0 | 13 | 4 | 650759 | +0.0% | 139186 | PASS |
