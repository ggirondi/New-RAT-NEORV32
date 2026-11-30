# Pool-size sweep: jfdctint, critical function jfdctint_jpeg_fdct_islow (12.7% of instructions)

Pool order: least-used; compiler riscv-none-elf-gcc -Os

| Pool | Pool registers | Registers used | Stack ops (static) | Cycles | vs ref | Instructions | Result |
|---|---|---|---|---|---|---|---|
| ref | all | 25 | 18 | 5436 | +0.0% | 1336 | PASS |
| 0 | - | does not compile | | | | | |
| 1 | s11 | 3 | 192 | 14128 | +159.9% | 3324 | PASS |
| 2 | s11 s9 | 4 | 140 | 11530 | +112.1% | 2790 | PASS |
| 3 | s11 s9 t3 | 5 | 105 | 10152 | +86.8% | 2500 | PASS |
| 4 | s11 s9 t3 t4 | 6 | 80 | 9136 | +68.1% | 2292 | PASS |
| 5 | s11 s9 t3 t4 t5 | 7 | 63 | 8282 | +52.4% | 2090 | PASS |
| 6 | s11 s9 t3 t4 t5 t6 | 8 | 52 | 7636 | +40.5% | 1944 | PASS |
| 7 | s11 s9 t3 t4 t5 t6 t2 | 9 | 42 | 7175 | +32.0% | 1844 | PASS |
| 8 | s11 s9 t3 t4 t5 t6 t2 a7 | 10 | 36 | 6825 | +25.6% | 1762 | PASS |
| 10 | s11 s9 t3 t4 t5 t6 t2 a7 t1 t0 | 12 | 30 | 6333 | +16.5% | 1630 | PASS |
| 12 | s11 s9 t3 t4 t5 t6 t2 a7 t1 t0 a6 s3 | 14 | 32 | 6178 | +13.6% | 1560 | PASS |
