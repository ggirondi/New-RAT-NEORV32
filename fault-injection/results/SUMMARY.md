# Results (GHDL simulation, NEORV32 1.13.0, GCC 14.2 -Os)

![cost against pool size](pool_sweep.png)

## Pool-size sweep: mlp, critical function mlp_forward (87.4% of instructions)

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

## Pool-size sweep: pathfinder, critical function pathfinder_kernel (78.7% of instructions)

Pool order: least-used; compiler riscv-none-elf-gcc -Os

| Pool | Pool registers | Registers used | Stack ops (static) | Cycles | vs ref | Instructions | Result |
|---|---|---|---|---|---|---|---|
| ref | all | 14 | 0 | 129755 | +0.0% | 33548 | PASS |
| 0 | - | 6 | 28 | 235805 | +81.7% | 55688 | PASS |
| 1 | s11 | 7 | 29 | 182655 | +40.8% | 43849 | PASS |
| 2 | s11 s7 | 8 | 26 | 182168 | +40.4% | 43790 | PASS |
| 3 | s11 s7 s8 | 9 | 22 | 160543 | +23.7% | 39761 | PASS |
| 4 | s11 s7 s8 s9 | 10 | 20 | 160078 | +23.4% | 39668 | PASS |
| 5 | s11 s7 s8 s9 t2 | 11 | 16 | 159610 | +23.0% | 39575 | PASS |
| 6 | s11 s7 s8 s9 t2 s6 | 12 | 16 | 148616 | +14.5% | 37592 | PASS |
| 7 | s11 s7 s8 s9 t2 s6 s5 | 13 | 16 | 148431 | +14.4% | 37561 | PASS |
| 8 | s11 s7 s8 s9 t2 s6 s5 s3 | 14 | 16 | 130025 | +0.2% | 33597 | PASS |
| 10 | s11 s7 s8 s9 t2 s6 s5 s3 t1 s4 | 15 | 14 | 129830 | +0.1% | 33564 | PASS |
| 12 | s11 s7 s8 s9 t2 s6 s5 s3 t1 s4 t3 t4 | 15 | 10 | 129810 | +0.0% | 33560 | PASS |

## Pool-size sweep: pathfinder, critical function pathfinder_kernel (78.7% of instructions)

Pool order: args-first; compiler riscv-none-elf-gcc -Os

| Pool | Pool registers | Registers used | Stack ops (static) | Cycles | vs ref | Instructions | Result |
|---|---|---|---|---|---|---|---|
| ref | all | 14 | 0 | 129755 | +0.0% | 33548 | PASS |
| 0 | - | 6 | 28 | 235805 | +81.7% | 55688 | PASS |
| 1 | a5 | 7 | 25 | 192529 | +48.4% | 45861 | PASS |
| 2 | a5 a6 | 8 | 22 | 182148 | +40.4% | 43786 | PASS |
| 3 | a5 a6 a7 | 9 | 18 | 181616 | +40.0% | 43661 | PASS |
| 4 | a5 a6 a7 t0 | 10 | 12 | 160043 | +23.3% | 39661 | PASS |
| 5 | a5 a6 a7 t0 t1 | 11 | 8 | 159570 | +23.0% | 39567 | PASS |
| 6 | a5 a6 a7 t0 t1 t2 | 12 | 6 | 141117 | +8.8% | 35599 | PASS |
| 7 | a5 a6 a7 t0 t1 t2 t3 | 13 | 4 | 130113 | +0.3% | 33614 | PASS |
| 8 | a5 a6 a7 t0 t1 t2 t3 t4 | 14 | 2 | 129918 | +0.1% | 33581 | PASS |
| 10 | a5 a6 a7 t0 t1 t2 t3 t4 t5 t6 | 14 | 0 | 129755 | +0.0% | 33548 | PASS |
| 12 | a5 a6 a7 t0 t1 t2 t3 t4 t5 t6 s0 s1 | 14 | 0 | 129755 | +0.0% | 33548 | PASS |

## Pool-size sweep: matrix1, critical function matrix1_main (44.6% of instructions)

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

## Pool-size sweep: jfdctint, critical function jfdctint_jpeg_fdct_islow (12.7% of instructions)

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

## Pool-size sweep: bsort, critical function bsort_BubbleSort (83.3% of instructions)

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

## Fault-injection check: matrix1, 40 runs, reference vs pool of 6

```

matrix1: results/fi_matrix1/ref
  fault-free run: 31054 cycles; 40 injections
  VANISH       8   20.0%
  ONA         15   37.5%
  OMM          6   15.0%
  UT          10   25.0%
  HANG         1    2.5%
  failures (OMM+UT+HANG) 17 = 42.5%   error margin at 95%: +/-15.5 points
  failures per injected register (injections / failures):
    ra 2/2   gp 2/1   tp 1/0   t0 1/0   t1 1/0   t2 1/0   s1 1/0   a0 2/2
    a1 1/1   a2 3/3   a3 2/2   a4 2/2   a5 1/1   a6 2/0   a7 2/2   s2 1/0
    s4 2/0   s5 1/0   s6 4/0   s7 1/0   s8 1/0   s9 1/0   s11 1/0   t3 2/0
    t4 1/1   t6 1/0

matrix1: results/fi_matrix1/rat6
  fault-free run: 36698 cycles; 40 injections
  VANISH      13   32.5%
  ONA         11   27.5%
  OMM          5   12.5%
  UT           9   22.5%
  HANG         2    5.0%
  failures (OMM+UT+HANG) 16 = 40.0%   error margin at 95%: +/-15.5 points
  failures per injected register (injections / failures):
    ra 2/2   gp 2/1   tp 1/0   t0* 1/0   t1* 1/0   t2 1/1   s1* 1/0   a0 2/2
    a1 1/1   a2 3/3   a3* 2/0   a4* 2/0   a5* 1/0   a6* 2/0   a7* 2/0   s2* 1/0
    s4* 2/0   s5* 1/0   s6* 4/0   s7 1/1   s8 1/1   s9 1/1   s11 1/1   t3 2/2
    t4* 1/0   t6* 1/0
  * = hidden from the critical function by RAT: 22 injections, 0 failures

Comparison (results/fi_matrix1/ref -> results/fi_matrix1/rat6)
  failure rate 42.5% -> 40.0%, run time 31054 -> 36698 cycles (+18.2%)
  MWTF ratio (>1 = RAT build does more work between failures): 0.90
  same faults, outcome in reference -> RAT build:
    fail -> ok  : 8
    ok   -> fail: 7
    fail -> fail: 9
    ok   -> ok  : 16
```

40 runs give a +/-15.5-point margin: this only shows the injector works. Use 3,100 runs on the board for real numbers.
