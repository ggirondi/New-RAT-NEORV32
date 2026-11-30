# Pool-size sweep: pathfinder, critical function pathfinder_kernel (78.8% of instructions)

Pool order: least-used; compiler clang-12.0.1-rat/build/bin/clang -O2

| Pool | Pool registers | Registers used | Stack ops (static) | Cycles | vs ref | Instructions | Result |
|---|---|---|---|---|---|---|---|
| ref | all | 18 | 4 | 117251 | +0.0% | 33697 | PASS |
| 0 | - | 7 | 33 | 140111 | +19.5% | 38013 | PASS |
| 1 | s5 | 8 | 33 | 130351 | +11.2% | 36061 | PASS |
| 2 | s5 s9 | 9 | 35 | 130359 | +11.2% | 36062 | PASS |
| 3 | s5 s9 s10 | 10 | 35 | 119725 | +2.1% | 34110 | PASS |
| 4 | s5 s9 s10 s4 | 11 | 37 | 119735 | +2.1% | 34112 | PASS |
| 5 | s5 s9 s10 s4 s8 | 12 | 32 | 118872 | +1.4% | 33958 | PASS |
| 6 | s5 s9 s10 s4 s8 t2 | 13 | 29 | 118469 | +1.0% | 33896 | PASS |
| 7 | s5 s9 s10 s4 s8 t2 s7 | 14 | 25 | 118132 | +0.8% | 33867 | PASS |
| 8 | s5 s9 s10 s4 s8 t2 s7 s3 | 15 | 23 | 117792 | +0.5% | 33805 | PASS |
| 9 | s5 s9 s10 s4 s8 t2 s7 s3 t1 | 16 | 21 | 117631 | +0.3% | 33773 | PASS |
| 10 | s5 s9 s10 s4 s8 t2 s7 s3 t1 t0 | 17 | 21 | 117631 | +0.3% | 33773 | PASS |
| 11 | s5 s9 s10 s4 s8 t2 s7 s3 t1 t0 s6 | 18 | 18 | 117321 | +0.1% | 33711 | PASS |
| 12 | s5 s9 s10 s4 s8 t2 s7 s3 t1 t0 s6 t5 | 18 | 16 | 117311 | +0.1% | 33709 | PASS |
