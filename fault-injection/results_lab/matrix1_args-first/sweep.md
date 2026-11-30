# Pool-size sweep: matrix1, critical function matrix1_main (44.7% of instructions)

Pool order: args-first; compiler riscv-none-elf-gcc -Os

| Pool | Pool registers | Registers used | Stack ops (static) | Cycles | vs ref | Instructions | Result |
|---|---|---|---|---|---|---|---|
| ref | all | 13 | 0 | 30793 | +0.0% | 8673 | PASS |
| 6 | a3 a4 a5 a6 a7 t0 | 10 | 6 | 36452 | +18.4% | 9806 | PASS |
