# clang-12.0.1-rat

LLVM/Clang 12.0.1 with the RAT register allocators, from the authors of RAT (J. Gava et al.).
Besides LLVM's standard allocators it adds a RAT version of each: fastX (fast), and the `b`, `g`
and `p` variants (basic, greedy, PBQP). It targets RISC-V among others.

The compiler itself is not stored in the repository (its files exceed GitHub's size limit).
It is attached to the GitHub Release `clang-12.0.1-rat` as `clang-12.0.1-rat-bin.zip`, which
contains `build/bin`, `build/lib/clang` and three example files (`test.c`, `app.c`, `test.s`).

```bash
gh release download clang-12.0.1-rat -p clang-12.0.1-rat-bin.zip
unzip clang-12.0.1-rat-bin.zip
build/bin/clang --version
```

Example, restricting `pathfinder_kernel` to a pool of three registers on RV32:

```bash
build/bin/clang --target=riscv32 -march=rv32im -mabi=ilp32 -O0 -c pathfinder_kernel.c \
  -mllvm -regalloc=fastX -mllvm -funcListf=pathfinder_kernel -mllvm -regPoolGPf=X21,X25,X26
```

| Option (each after `-mllvm`) | Meaning |
|---|---|
| `-regalloc=fastX` | use the RAT fast allocator |
| `-funcListf=f1,f2` | critical functions |
| `-regPoolGPf=X21,X25,...` | general-purpose pool, LLVM register names X0..X31 |
| `-regPoolFPf=...` | floating-point pool |
| `-allFuncsf` | apply the pool to every function |

See `../fault-injection/README.md` for using it in the sweeps and fault-injection campaigns.
