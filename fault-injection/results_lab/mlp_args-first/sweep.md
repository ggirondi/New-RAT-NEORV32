# Pool-size sweep: mlp, critical function mlp_forward (87.4% of instructions)

Pool order: args-first; compiler riscv-none-elf-gcc -Os

| Pool | Pool registers | Registers used | Stack ops (static) | Cycles | vs ref | Instructions | Result |
|---|---|---|---|---|---|---|---|
| ref | all | 16 | 0 | 193176 | +0.0% | 53324 | PASS |
| 0 | - | 3 | 59 | 539393 | +179.2% | 127004 | PASS |
| 1 | a2 | 4 | 49 | 538221 | +178.6% | 126723 | PASS |
| 2 | a2 a3 | 5 | 31 | 342781 | +77.4% | 87641 | PASS |
| 3 | a2 a3 a4 | 6 | 24 | 276734 | +43.3% | 74434 | PASS |
| 4 | a2 a3 a4 a5 | 7 | 19 | 241417 | +25.0% | 67204 | PASS |
| 5 | a2 a3 a4 a5 a6 | 8 | 15 | 272225 | +40.9% | 73278 | PASS |
| 6 | a2 a3 a4 a5 a6 a7 | 9 | 8 | 270115 | +39.8% | 72862 | PASS |
| 7 | a2 a3 a4 a5 a6 a7 t0 | 10 | 6 | 238001 | +23.2% | 66261 | PASS |
| 8 | a2 a3 a4 a5 a6 a7 t0 t1 | 11 | 6 | 237941 | +23.2% | 66231 | PASS |
| 9 | a2 a3 a4 a5 a6 a7 t0 t1 t2 | 12 | 4 | 237886 | +23.1% | 66220 | PASS |
| 10 | a2 a3 a4 a5 a6 a7 t0 t1 t2 t3 | 13 | 4 | 225344 | +16.7% | 59949 | PASS |
| 11 | a2 a3 a4 a5 a6 a7 t0 t1 t2 t3 t4 | 14 | 2 | 225179 | +16.6% | 59916 | PASS |
| 12 | a2 a3 a4 a5 a6 a7 t0 t1 t2 t3 t4 t5 | 15 | 0 | 193174 | -0.0% | 53323 | PASS |
