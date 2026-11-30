# Pool-size sweep: matrix1, critical function matrix1_main (44.6% of instructions)

Pool order: least-used; compiler riscv-none-elf-gcc -Os

| Pool | Pool registers | Registers used | Stack ops (static) | Cycles | vs ref | Instructions | Result |
|---|---|---|---|---|---|---|---|
| ref | all | 13 | 0 | 30811 | +0.0% | 8682 | PASS |
| 0 | - | 4 | 20 | 58000 | +88.2% | 14870 | PASS |
| 1 | s11 | 5 | 21 | 55729 | +80.9% | 14265 | PASS |
| 2 | s11 t3 | 6 | 16 | 55526 | +80.2% | 14225 | PASS |
| 3 | s11 t3 t2 | 7 | 12 | 44726 | +45.2% | 12125 | PASS |
| 4 | s11 t3 t2 s7 | 8 | 10 | 43097 | +39.9% | 11434 | PASS |
| 5 | s11 t3 t2 s7 s8 | 9 | 10 | 36463 | +18.3% | 9819 | PASS |
| 6 | s11 t3 t2 s7 s8 s9 | 10 | 12 | 36455 | +18.3% | 9812 | PASS |
| 7 | s11 t3 t2 s7 s8 s9 t5 | 11 | 12 | 36455 | +18.3% | 9812 | PASS |
| 8 | s11 t3 t2 s7 s8 s9 t5 t1 | 12 | 10 | 31405 | +1.9% | 8802 | PASS |
| 10 | s11 t3 t2 s7 s8 s9 t5 t1 t0 s6 | 14 | 10 | 30865 | +0.2% | 8694 | PASS |
| 12 | s11 t3 t2 s7 s8 s9 t5 t1 t0 s6 s5 s3 | 14 | 10 | 30865 | +0.2% | 8694 | PASS |
