# Pool-size sweep: pathfinder, critical function pathfinder_kernel (93.8% of instructions)

Pool order: least-used; compiler clang-12.0.1-rat/build/bin/clang -O0

| Pool | Pool registers | Registers used | Stack ops (static) | Cycles | vs ref | Instructions | Result |
|---|---|---|---|---|---|---|---|
| ref | all | 8 | 4 | 650747 | +0.0% | 139180 | PASS |
| 0 | - | 8 | 4 | 650747 | +0.0% | 139180 | PASS |
| 1 | s5 | 8 | 4 | 650747 | +0.0% | 139180 | PASS |
| 2 | s5 s9 | 8 | 4 | 650747 | +0.0% | 139180 | PASS |
| 3 | s5 s9 s10 | 8 | 4 | 650747 | +0.0% | 139180 | PASS |
| 4 | s5 s9 s10 a7 | 8 | 4 | 650747 | +0.0% | 139180 | PASS |
| 5 | s5 s9 s10 a7 t3 | 8 | 4 | 650747 | +0.0% | 139180 | PASS |
| 6 | s5 s9 s10 a7 t3 t4 | 8 | 4 | 650747 | +0.0% | 139180 | PASS |
| 7 | s5 s9 s10 a7 t3 t4 t5 | 8 | 4 | 650747 | +0.0% | 139180 | PASS |
| 8 | s5 s9 s10 a7 t3 t4 t5 t6 | 8 | 4 | 650747 | +0.0% | 139180 | PASS |
| 9 | s5 s9 s10 a7 t3 t4 t5 t6 s4 | 8 | 4 | 650747 | +0.0% | 139180 | PASS |
| 10 | s5 s9 s10 a7 t3 t4 t5 t6 s4 t2 | 8 | 4 | 650747 | +0.0% | 139180 | PASS |
| 11 | s5 s9 s10 a7 t3 t4 t5 t6 s4 t2 t1 | 8 | 4 | 650747 | +0.0% | 139180 | PASS |
| 12 | s5 s9 s10 a7 t3 t4 t5 t6 s4 t2 t1 t0 | 8 | 4 | 650747 | +0.0% | 139180 | PASS |
