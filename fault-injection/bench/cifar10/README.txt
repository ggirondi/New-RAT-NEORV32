cifar10: the CIFAR-10 CNN of the CMSIS-NN example, the network of the RAT TNS 2023 paper
(Gava et al., "A Lightweight Mitigation Technique for Resource-constrained Devices Executing DNN
Inference Models under Neutron Radiation"), which used it on Cortex-M4/M7 with RAT on the first
convolution layer.

Source: CMSIS_5 tag 5.7.0 (the last release with the example),
  CMSIS/NN/Examples/ARM/arm_nn_examples/cifar10 (weights, image, layer parameters: unchanged)
  CMSIS/NN/Source, CMSIS/NN/Include (the six layer functions used, unchanged; Apache-2.0)
arm_math.h here is a small stand-in for CMSIS-DSP's: types, status codes, __SSAT/__USAT in C.
ARM_MATH_DSP is not defined, so CMSIS-NN runs its plain C code (RISC-V has no Arm SIMD).

Network: conv 5x5 3->32 + ReLU + max-pool 3x3/2, conv 5x5 32->16 + ReLU + pool, conv 5x5
16->32 + ReLU + pool, fully connected 512->10, softmax; int8 (q7). About 6.6 million MACs.
Weights 33 KB (const, in IMEM; the example keeps them in RAM), buffers 44 KB.
Changes to the example: weights const; softmax writes into a separate array, so both the
logits and the softmax output are checked. One inference on the example image (class 8, ship).

RAT: the critical file is arm_convolve_HWC_q7_RGB.c, the first convolution (46% of the
executed instructions). It takes 15 arguments, so a0..a7 always stay available
(KERNEL_ARGS=8): a pool of N means N registers besides a0..a7, sp, gp, tp, ra.
Faults are injected over the whole inference, as for the other benchmarks.

Size and time: 92 million instructions per inference (reference), CPI about 5.2 on NEORV32
-> about 480 million cycles, 3.8 s at 125 MHz. A 3,100-run campaign takes about 3.5 hours.
IMEM 64 KB, DMEM 64 KB.

GHDL is far too slow for this benchmark (one inference would take days); the sweep runs it in
the Unicorn emulator instead (tools/uc_run.py, sweep.py --emulator): exact instruction counts,
profile and PASS/FAIL, no cycle counts. Campaigns run on the board.
