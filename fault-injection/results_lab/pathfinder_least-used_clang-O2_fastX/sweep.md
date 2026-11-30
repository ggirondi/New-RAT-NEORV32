# Pool-size sweep: pathfinder, critical function pathfinder_kernel (78.8% of instructions)

Pool order: least-used; compiler clang-12.0.1-rat/build/bin/clang -O2

| Pool | Pool registers | Registers used | Stack ops (static) | Cycles | vs ref | Instructions | Result |
|---|---|---|---|---|---|---|---|
| ref | all | 18 | 4 | 117251 | +0.0% | 33697 | PASS |
| 1 | s5 |  |  | does not compile | | | |
| 2 | s5 s9 | 8 | 88 | 362467 | +209.1% | 79879 | PASS |
| 3 | s5 s9 s10 | 9 | 89 | 352712 | +200.8% | 77928 | PASS |
| 4 | s5 s9 s10 s4 | 10 | 89 | 352712 | +200.8% | 77928 | PASS |
| 5 | s5 s9 s10 s4 s8 | 11 | 90 | 342957 | +192.5% | 75977 | PASS |
| 6 | s5 s9 s10 s4 s8 t2 | 12 | 89 | 333192 | +184.2% | 74024 | PASS |
| 7 | s5 s9 s10 s4 s8 t2 s7 | 13 | 91 | 333202 | +184.2% | 74026 | PASS |
| 8 | s5 s9 s10 s4 s8 t2 s7 s3 | 13 | 91 | 333202 | +184.2% | 74026 | PASS |
| 9 | s5 s9 s10 s4 s8 t2 s7 s3 t1 | 13 | 89 | 333192 | +184.2% | 74024 | PASS |
| 10 | s5 s9 s10 s4 s8 t2 s7 s3 t1 t0 | 13 | 87 | 333182 | +184.2% | 74022 | PASS |
| 11 | s5 s9 s10 s4 s8 t2 s7 s3 t1 t0 s6 | 13 | 87 | 333182 | +184.2% | 74022 | PASS |
| 12 | s5 s9 s10 s4 s8 t2 s7 s3 t1 t0 s6 t5 | 13 | 85 | 333172 | +184.2% | 74020 | PASS |
