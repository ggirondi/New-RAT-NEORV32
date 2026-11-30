# Pool-size sweep: matrix1, critical function matrix1_main (44.7% of instructions)

Pool order: least-used; compiler riscv-none-elf-gcc -Os

| Pool | Pool registers | Registers used | Stack ops (static) | Cycles | vs ref | Instructions | Result |
|---|---|---|---|---|---|---|---|
| ref | all | 13 | 0 | 30793 | +0.0% | 8673 | PASS |
| 0 | - | 4 | 24 | 57141 | +85.6% | 14494 | PASS |
| 1 | t2 | 5 | 19 | 55521 | +80.3% | 14164 | PASS |
| 2 | t2 s5 | 6 | 16 | 55328 | +79.7% | 14126 | PASS |
| 3 | t2 s5 s9 | 7 | 16 | 45260 | +47.0% | 12331 | PASS |
| 4 | t2 s5 s9 s10 | 8 | 12 | 38498 | +25.0% | 10820 | PASS |
| 5 | t2 s5 s9 s10 t5 | 9 | 12 | 38480 | +25.0% | 10811 | PASS |
| 6 | t2 s5 s9 s10 t5 s4 | 10 | 14 | 36492 | +18.5% | 9814 | PASS |
| 7 | t2 s5 s9 s10 t5 s4 t1 | 11 | 12 | 36437 | +18.3% | 9803 | PASS |
| 8 | t2 s5 s9 s10 t5 s4 t1 t0 | 12 | 10 | 31387 | +1.9% | 8793 | PASS |
| 9 | t2 s5 s9 s10 t5 s4 t1 t0 s8 | 13 | 12 | 31397 | +2.0% | 8795 | PASS |
| 10 | t2 s5 s9 s10 t5 s4 t1 t0 s8 s7 | 14 | 12 | 30857 | +0.2% | 8687 | PASS |
| 11 | t2 s5 s9 s10 t5 s4 t1 t0 s8 s7 s3 | 14 | 12 | 30857 | +0.2% | 8687 | PASS |
| 12 | t2 s5 s9 s10 t5 s4 t1 t0 s8 s7 s3 s6 | 14 | 12 | 30857 | +0.2% | 8687 | PASS |
