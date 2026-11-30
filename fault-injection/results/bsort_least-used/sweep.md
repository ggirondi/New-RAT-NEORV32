# Pool-size sweep: bsort, critical function bsort_BubbleSort (83.3% of instructions)

Pool order: least-used; compiler riscv-none-elf-gcc -Os

| Pool | Pool registers | Registers used | Stack ops (static) | Cycles | vs ref | Instructions | Result |
|---|---|---|---|---|---|---|---|
| ref | all | 9 | 0 | 200777 | +0.0% | 51478 | PASS |
| 0 | - | does not compile | | | | | |
| 1 | s11 | 3 | 26 | 582498 | +190.1% | 133898 | PASS |
| 2 | s11 t3 | 4 | 17 | 368283 | +83.4% | 88085 | PASS |
| 3 | s11 t3 t4 | 5 | 12 | 254618 | +26.8% | 62363 | PASS |
| 4 | s11 t3 t4 t5 | 6 | 7 | 227417 | +13.3% | 56923 | PASS |
| 5 | s11 t3 t4 t5 t6 | 7 | 4 | 211577 | +5.4% | 56725 | PASS |
| 6 | s11 t3 t4 t5 t6 t2 | 8 | 4 | 211381 | +5.3% | 56627 | PASS |
| 7 | s11 t3 t4 t5 t6 t2 s7 | 9 | 6 | 201103 | +0.2% | 51485 | PASS |
| 8 | s11 t3 t4 t5 t6 t2 s7 s8 | 10 | 6 | 200811 | +0.0% | 51486 | PASS |
| 10 | s11 t3 t4 t5 t6 t2 s7 s8 s9 t0 | 10 | 4 | 200801 | +0.0% | 51484 | PASS |
| 12 | s11 t3 t4 t5 t6 t2 s7 s8 s9 t0 s6 s5 | 10 | 4 | 200801 | +0.0% | 51484 | PASS |
