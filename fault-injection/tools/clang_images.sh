#!/usr/bin/env bash
# The GCC campaigns again, with the RAT authors' Clang 12 and their fastX allocator: pool sweeps in
# the emulator, then three multi-campaign images (one bitstream each).
#
#   tools/clang_images.sh <NEORV32_HOME> <clang> [runs]          runs default 3100
#   CIFAR_RUNS=1000 tools/clang_images.sh ...   fewer runs for the CIFAR-10 image only
#
# Builds per benchmark (critical file compiled with Clang 12 -Os, the rest with GCC as always):
#   cref     Clang, no restriction (the reference for the Clang builds)
#   cfx_lu6  fastX on every function of the critical file (-allFuncsf), pool of 6, least-used
#   cfx_af6  the same, args-first order (dijkstra: pool 8, fastX cannot allocate it with fewer)
#   cff_lu6  Clang with -ffixed-x, pool of 6, least-used: same mechanism as GCC, other compiler
#   matrix1 also cfx_lu8 (as GCC lu8)
#   SKIP_CIFAR=1 tools/clang_images.sh ...      without the CIFAR-10 image
#   SKIP_SWEEPS=1 tools/clang_images.sh ...     images only (sweeps already done)
#   SPLIT_KERNELS=1 tools/clang_images.sh ...   image 1 as fi_clang_1a (matrix1, pathfinder) and
#                                               fi_clang_1b (mlp)
#   ONE_IMAGE=1 tools/clang_images.sh ...       all except CIFAR-10 in one image (results/fi_clang_all),
#                                               for a design without the NEORV32 Pblock
# Images:
#   results/fi_clang_1        matrix1, pathfinder, mlp  (13 units, IMEM 64 KB, DMEM 16 KB)
#   results/fi_clang_2        dhrystone                 ( 4 units, IMEM 32 KB, DMEM 64 KB)
#   results/fi_clang_3        multiply                  ( 4 units, IMEM 64 KB, DMEM 16 KB)
#   results/fi_clang_4        dijkstra                  ( 4 units, IMEM 32 KB, DMEM 32 KB)
#   results/fi_clang_cifar10  cifar10: cref, cfx_lu6, cfx_af6, cff_lu6 (4 units, IMEM 64 KB, DMEM 64 KB,
#                             48 RAMB36: needs a larger Pblock; about 19 hours at 3100 runs)
# Multi-campaign images link without GP relaxation (see fi_multi.sh): no unit uses gp, so compare
# them with the GCC campaigns leaving out the faults in gp.
set -euo pipefail
NV=${1:?NEORV32 folder}
CL=${2:?clang of the RAT authors}
RUNS=${3:-3100}
CIFAR_RUNS=${CIFAR_RUNS:-$RUNS}
cd "$(dirname "$0")/.."
S="python3 tools/sweep.py"
E="--emulator --cc $CL --opt=-Os"
R=results
if [ "${SKIP_SWEEPS:-0}" != 1 ]; then
for b in matrix1 pathfinder mlp dijkstra dhrystone multiply cifar10; do
  $S bench/$b "$NV" $E --style fastx-file --pools 6,8
  $S bench/$b "$NV" $E --style fastx-file --order args-first --pools 6,8
done
for b in matrix1 pathfinder mlp cifar10; do $S bench/$b "$NV" $E --pools 6; done
for b in dijkstra dhrystone multiply; do $S bench/$b "$NV" $E --args 8 --pools 6; done
fi

T=$(basename "$CL")-Os          # sweep.py names its result folders <bench>_<order>_<compiler><opt>...
fx() { echo "$R/${1}_${2}_${T}_fastXfile/pool${3}/flags.txt"; }
ff() { echo "$R/${1}_least-used_${T}${2}/pool6/flags.txt"; }
units() {   # units <bench> [ffixed suffix]
  local b=$1 afp=6
  [ "$b" = dijkstra ] && afp=8
  echo "${b}_cref=bench/$b=- ${b}_cfx_lu6=bench/$b=$(fx $b least-used 6)" \
       "${b}_cfx_af6=bench/$b=$(fx $b args-first $afp) ${b}_cff_lu6=bench/$b=$(ff $b "${2:-}")"
}
export CC=$CL OPT=-Os
# Everything except CIFAR-10 in four images. In the PYNQ-ZU design the NEORV32 Pblock has 36
# RAMB36 tiles; the IMEM ROM takes one per 2 KB of program image (rounded up to a power of two)
# and DMEM one per 4 KB: an image may be up to 64 KB with DMEM 16 KB, or up to 32 KB with
# DMEM 64 KB (fi_multi.sh prints the count). The units of a benchmark share their
# read-only tables (share_ro.py).
if [ "${ONE_IMAGE:-0}" = 1 ]; then   # no Pblock: the whole device's block RAM is available
BRAM_TILES=144 tools/fi_multi.sh "$NV" "$RUNS" $R/fi_clang_all board $(units matrix1) \
  matrix1_cfx_lu8=bench/matrix1=$(fx matrix1 least-used 8) $(units pathfinder) $(units mlp) \
  $(units dhrystone _args8) $(units multiply _args8) $(units dijkstra _args8)
else
if [ "${SPLIT_KERNELS:-0}" = 1 ]; then    # image 1 as two smaller images (ROM 32 KB each)
tools/fi_multi.sh "$NV" "$RUNS" $R/fi_clang_1a board $(units matrix1) \
  matrix1_cfx_lu8=bench/matrix1=$(fx matrix1 least-used 8) $(units pathfinder)
tools/fi_multi.sh "$NV" "$RUNS" $R/fi_clang_1b board $(units mlp)
else
tools/fi_multi.sh "$NV" "$RUNS" $R/fi_clang_1 board $(units matrix1) \
  matrix1_cfx_lu8=bench/matrix1=$(fx matrix1 least-used 8) $(units pathfinder) $(units mlp)
fi
tools/fi_multi.sh "$NV" "$RUNS" $R/fi_clang_2 board $(units dhrystone _args8)
tools/fi_multi.sh "$NV" "$RUNS" $R/fi_clang_3 board $(units multiply _args8)
tools/fi_multi.sh "$NV" "$RUNS" $R/fi_clang_4 board $(units dijkstra _args8)
fi
# CIFAR-10 needs 48 RAMB36 tiles even for one build: only without (or with a larger) Pblock
[ "${SKIP_CIFAR:-0}" = 1 ] || BRAM_TILES=144 tools/fi_multi.sh "$NV" "$CIFAR_RUNS" $R/fi_clang_cifar10 board \
  cifar10_cref=bench/cifar10=- cifar10_cfx_lu6=bench/cifar10=$(fx cifar10 least-used 6) \
  cifar10_cfx_af6=bench/cifar10=$(fx cifar10 args-first 6) cifar10_cff_lu6=bench/cifar10=$(ff cifar10)
echo
echo "Images: $R/fi_clang_1 to $R/fi_clang_4 and (unless SKIP_CIFAR=1) $R/fi_clang_cifar10 (memory sizes above)"
