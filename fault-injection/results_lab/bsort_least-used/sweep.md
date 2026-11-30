# Pool-size sweep: bsort, critical function bsort_BubbleSort (83.4% of instructions)

Pool order: least-used; compiler riscv-none-elf-gcc -Os

| Pool | Pool registers | Registers used | Stack ops (static) | Cycles | vs ref | Instructions | Result |
|---|---|---|---|---|---|---|---|
| ref | all | 9 | 0 | 200777 | +0.0% | 51478 | PASS |
| 1 | t3 | 3 | 24 | 582488 | +190.1% | 133896 | PASS |
| 2 | t3 t4 | 4 | 15 | 368273 | +83.4% | 88083 | PASS |
| 3 | t3 t4 t5 | 5 | 10 | 254608 | +26.8% | 62361 | PASS |
| 4 | t3 t4 t5 t6 | 6 | 5 | 227407 | +13.3% | 56921 | PASS |
| 5 | t3 t4 t5 t6 t2 | 7 | 2 | 211567 | +5.4% | 56723 | PASS |
| 6 | t3 t4 t5 t6 t2 s5 | 8 | 4 | 211381 | +5.3% | 56627 | PASS |
| 7 | t3 t4 t5 t6 t2 s5 s9 | 9 | 6 | 201103 | +0.2% | 51485 | PASS |
| 8 | t3 t4 t5 t6 t2 s5 s9 s10 | 10 | 6 | 200811 | +0.0% | 51486 | PASS |
| 9 | t3 t4 t5 t6 t2 s5 s9 s10 s4 | 10 | 6 | 200811 | +0.0% | 51486 | PASS |
| 10 | t3 t4 t5 t6 t2 s5 s9 s10 s4 t0 | 10 | 4 | 200801 | +0.0% | 51484 | PASS |
| 11 | t3 t4 t5 t6 t2 s5 s9 s10 s4 t0 s8 | 10 | 4 | 200801 | +0.0% | 51484 | PASS |
| 12 | t3 t4 t5 t6 t2 s5 s9 s10 s4 t0 s8 s7 | 10 | 4 | 200801 | +0.0% | 51484 | PASS |
