#!/usr/bin/env bash
# Build one benchmark for NEORV32, with RAT register restriction on its critical file only.
#
#   tools/rat_build.sh <bench dir> <NEORV32_HOME> "<-ffixed-x.. flags>" [make target]
#     make target: image (default: neorv32_imem_image.vhd in the bench dir, for GHDL),
#                  install (copies the image into NEORV32_HOME/rtl/core, for Vivado), exe
#   Environment:  MAIN=fi_main.c   build the fault-injection program instead of rat_main.c
#                 CC=clang OPT=-O0 compiler and optimisation level of the critical file
#                 (any clang works, including the RAT authors' build: CC=~/rat_orig/build/bin/clang
#                  with RAT_FLAGS="-mllvm -regalloc=fastX -mllvm -funcListf=<f> -mllvm -regPoolGPf=X21,...")
#                 EXTRA="..."      extra flags for the whole program (e.g. -DUART_SETUP_4ARGS)
#
# The bench dir has a bench.conf: KERNEL_SRC, KERNEL_FUNC, KERNEL_ARGS, OTHER_SRC, IMEM_KB, DMEM_KB.
# Exit code 3 = the critical file does not compile with these flags (pool too small).
set -euo pipefail
BENCH=$(cd "${1:?benchmark folder}" && pwd)
NEORV32_HOME=$(cd "${2:?NEORV32 folder}" && pwd)
RAT_FLAGS=${3-}
TARGET=${4:-image}
TOOLS=$(cd "$(dirname "$0")" && pwd)
MAIN=${MAIN:-rat_main.c}
CC=${CC:-riscv-none-elf-gcc}
OPT=${OPT:--Os}
EXTRA=${EXTRA-}
OTHER_SRC=""; IMEM_KB=32; DMEM_KB=8; KERNEL_CFLAGS=""; KERNEL_CFLAGS_GCC=""
source "$BENCH/bench.conf"
MARCH=rv32im_zicsr_zifencei
OBJ="$BENCH/kernel_rat.o"

IS_CLANG=0
[[ "$(basename "$CC")" == clang* ]] && IS_CLANG=1
if [ $IS_CLANG = 1 ]; then
  # older clang (e.g. 12) does not know the _zicsr_zifencei suffixes; the kernel needs neither
  # the C library headers (string.h, stdio.h) come from the GCC toolchain's newlib
  NEWLIB_INC="$(dirname "$(command -v riscv-none-elf-gcc)")/../riscv-none-elf/include"
  CCFLAGS="--target=riscv32-unknown-elf -march=${KMARCH:-rv32im} -mabi=ilp32 $OPT -ffreestanding -ffunction-sections -fdata-sections -isystem $NEWLIB_INC"
else
  CCFLAGS="-march=$MARCH -mabi=ilp32 $OPT -ffunction-sections -fdata-sections $KERNEL_CFLAGS_GCC"
fi
if ! $CC $CCFLAGS $KERNEL_CFLAGS $EXTRA $RAT_FLAGS -I"$BENCH" -I"$TOOLS" -I"$NEORV32_HOME/sw/lib/include" \
       -c "$BENCH/$KERNEL_SRC" -o "$OBJ" 2> "$BENCH/kernel_rat.err"; then
  echo "COMPILE_FAIL: $(grep -m1 -i error "$BENCH/kernel_rat.err")"
  exit 3
fi
# clang and GCC label the ISA with different versions; drop clang's label so the linker accepts it
[ $IS_CLANG = 1 ] && riscv-none-elf-objcopy --remove-section .riscv.attributes "$OBJ"
riscv-none-elf-objdump -d "$OBJ" > "$BENCH/kernel_rat.dis"
python3 "$TOOLS/regs_used.py" "$BENCH/kernel_rat.dis" "$KERNEL_FUNC"

LDX=""; RES=0
# fault injector: its state, saved registers and trap stack in the bottom 1 KB of DMEM
[ "$MAIN" = "fi_main.c" ] && { LDX=""; RES=1024; }
SRCS="$TOOLS/$MAIN $BENCH/bench.c"
for s in $OTHER_SRC; do SRCS="$SRCS $BENCH/$s"; done
make -s -C "$BENCH" -f "$TOOLS/app.mk" NEORV32_HOME="$NEORV32_HOME" MARCH=$MARCH \
     IMEM_KB=$IMEM_KB DMEM_KB=$DMEM_KB RAM_RESERVE=$RES APP_SRC="$SRCS" APP_INC="-I $BENCH -I $TOOLS" \
     APP_OBJ="$OBJ" USER_FLAGS+="$EXTRA $LDX" clean_all $TARGET > "$BENCH/make.log" 2>&1 ||
  { cat "$BENCH/make.log"; exit 1; }
grep -A2 "Memory utilization" "$BENCH/make.log" | tail -1
