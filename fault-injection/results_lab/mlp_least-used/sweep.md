# Pool-size sweep: mlp, critical function mlp_forward (87.4% of instructions)

Pool order: least-used; compiler riscv-none-elf-gcc -Os

| Pool | Pool registers | Registers used | Stack ops (static) | Cycles | vs ref | Instructions | Result |
|---|---|---|---|---|---|---|---|
| ref | all | 16 | 0 | 193176 | +0.0% | 53324 | PASS |
| 0 | - | 3 | 59 | 539393 | +179.2% | 127004 | PASS |
| 1 | s5 | 4 | 51 | 538231 | +178.6% | 126725 | PASS |
| 2 | s5 s9 | 6 | 35 | 339701 | +75.9% | 87025 | PASS |
| 3 | s5 s9 s10 | 6 | 29 | 272841 | +41.2% | 73461 | PASS |
| 4 | s5 s9 s10 s4 | 7 | 27 | 241457 | +25.0% | 67212 | PASS |
| 5 | s5 s9 s10 s4 t6 | 8 | 23 | 272265 | +40.9% | 73286 | PASS |
| 6 | s5 s9 s10 s4 t6 s8 | 9 | 18 | 270165 | +39.9% | 72872 | PASS |
| 7 | s5 s9 s10 s4 t6 s8 s7 | 10 | 18 | 238061 | +23.2% | 66273 | PASS |
| 8 | s5 s9 s10 s4 t6 s8 s7 s3 | 11 | 20 | 238011 | +23.2% | 66245 | PASS |
| 9 | s5 s9 s10 s4 t6 s8 s7 s3 t1 | 12 | 18 | 237956 | +23.2% | 66234 | PASS |
| 10 | s5 s9 s10 s4 t6 s8 s7 s3 t1 s6 | 13 | 20 | 225424 | +16.7% | 59965 | PASS |
| 11 | s5 s9 s10 s4 t6 s8 s7 s3 t1 s6 s1 | 14 | 20 | 225269 | +16.6% | 59934 | PASS |
| 12 | s5 s9 s10 s4 t6 s8 s7 s3 t1 s6 s1 s0 | 15 | 20 | 193274 | +0.1% | 53343 | PASS |
