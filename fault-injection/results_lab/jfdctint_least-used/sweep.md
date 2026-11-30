# Pool-size sweep: jfdctint, critical function jfdctint_jpeg_fdct_islow (12.6% of instructions)

Pool order: least-used; compiler riscv-none-elf-gcc -Os

| Pool | Pool registers | Registers used | Stack ops (static) | Cycles | vs ref | Instructions | Result |
|---|---|---|---|---|---|---|---|
| ref | all | 25 | 18 | 5410 | +0.0% | 1323 | PASS |
| 0 | - | does not compile | | | | | |
| 1 | s9 | 3 | 196 | 14190 | +162.3% | 3328 | PASS |
| 2 | s9 s10 | 4 | 148 | 11626 | +114.9% | 2784 | PASS |
| 3 | s9 s10 t3 | 5 | 114 | 10178 | +88.1% | 2468 | PASS |
| 4 | s9 s10 t3 t4 | 6 | 84 | 9214 | +70.3% | 2304 | PASS |
| 5 | s9 s10 t3 t4 t5 | 7 | 63 | 8216 | +51.9% | 2078 | PASS |
| 6 | s9 s10 t3 t4 t5 t6 | 8 | 51 | 7530 | +39.2% | 1924 | PASS |
| 7 | s9 s10 t3 t4 t5 t6 t2 | 9 | 47 | 7228 | +33.6% | 1842 | PASS |
| 8 | s9 s10 t3 t4 t5 t6 t2 a7 | 10 | 43 | 6942 | +28.3% | 1768 | PASS |
| 9 | s9 s10 t3 t4 t5 t6 t2 a7 t1 | 11 | 40 | 6696 | +23.8% | 1702 | PASS |
| 10 | s9 s10 t3 t4 t5 t6 t2 a7 t1 a6 | 12 | 37 | 6450 | +19.2% | 1636 | PASS |
| 11 | s9 s10 t3 t4 t5 t6 t2 a7 t1 a6 t0 | 13 | 36 | 6421 | +18.7% | 1623 | PASS |
| 12 | s9 s10 t3 t4 t5 t6 t2 a7 t1 a6 t0 s3 | 14 | 38 | 6273 | +16.0% | 1567 | PASS |
