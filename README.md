# RAT on NEORV32

Register Allocation Technique (RAT) for soft-error mitigation, applied to the NEORV32 RISC-V
soft-core and evaluated with fault-injection campaigns in simulation and on an FPGA.

| Folder | Content |
|---|---|
| [`fault-injection/`](fault-injection) | Build flow, benchmarks, pool-size sweeps, the fault injector, analysis scripts and campaign logs |
| [`clang-12.0.1-rat/`](clang-12.0.1-rat) | The RAT authors' modified LLVM/Clang 12.0.1 (fastX allocator); the binaries are on the Releases page |

Start with [`fault-injection/README.md`](fault-injection/README.md).
