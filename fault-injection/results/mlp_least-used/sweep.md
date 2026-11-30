# Pool-size sweep: mlp, critical function mlp_forward (87.4% of instructions)

Pool order: least-used; compiler riscv-none-elf-gcc -Os

| Pool | Pool registers | Registers used | Stack ops (static) | Cycles | vs ref | Instructions | Result |
|---|---|---|---|---|---|---|---|
| ref | all | 16 | 0 | 193238 | +0.0% | 53355 | PASS |
| 0 | - | 3 | 50 | 473337 | +145.0% | 113866 | PASS |
| 1 | s11 | 4 | 44 | 569481 | +194.7% | 133079 | PASS |
| 2 | s11 s7 | 5 | 29 | 342855 | +77.4% | 87779 | PASS |
| 3 | s11 s7 s8 | 6 | 23 | 276635 | +43.2% | 74535 | PASS |
| 4 | s11 s7 s8 s9 | 7 | 19 | 260132 | +34.6% | 67263 | PASS |
| 5 | s11 s7 s8 s9 t0 | 8 | 15 | 240784 | +24.6% | 67138 | PASS |
| 6 | s11 s7 s8 s9 t0 s6 | 9 | 14 | 238844 | +23.6% | 66687 | PASS |
| 7 | s11 s7 s8 s9 t0 s6 s5 | 10 | 18 | 238143 | +23.2% | 66314 | PASS |
| 8 | s11 s7 s8 s9 t0 s6 s5 s3 | 11 | 20 | 225593 | +16.7% | 60036 | PASS |
| 10 | s11 s7 s8 s9 t0 s6 s5 s3 s4 s1 | 13 | 22 | 225496 | +16.7% | 59998 | PASS |
| 12 | s11 s7 s8 s9 t0 s6 s5 s3 s4 s1 s0 s10 | 15 | 22 | 193346 | +0.1% | 53376 | PASS |
