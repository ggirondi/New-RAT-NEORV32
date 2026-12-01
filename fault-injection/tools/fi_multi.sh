#!/usr/bin/env bash
# Several fault-injection campaigns in ONE program image, so one bitstream runs them all.
#
#   tools/fi_multi.sh <NEORV32_HOME> <runs> <out dir> <sim|board> <unit> [<unit> ...]
#
#   <unit> = <label>=<bench dir>=<flags file>     flags file: a flags.txt from a sweep
#            (results/<bench>_<order>/pool<N>/flags.txt), or "-" for the reference build
#   e.g.     ref=bench/dijkstra=-  lu6=bench/dijkstra=results/dijkstra_least-used/pool6/flags.txt
#
# Every unit is its benchmark (bench.c + kernel.c) compiled with its own flags; all its symbols
# are renamed u<k>_... (except weak ones, which the units share; large read-only tables of the
# same benchmark are made weak and shared by share_ro.py), so several builds of the same benchmark, or different benchmarks, live
# side by side. The units run one after the other with the same seed and run count, each from a
# freshly reset processor (see fi_main.c), each printing FIUNIT / FIBENCH / FI ... / FISUM.
#
#   board  build only: <out dir>/neorv32_imem_image.vhd goes to <neorv32>/rtl/core/ as usual.
#          The script prints the IMEM and DMEM sizes the bitstream needs.
#          After the campaign: python3 tools/fi_split.py <log> <out dir>
#   sim    run in GHDL, then split and report (slow: keep <runs> small)
#   GP relaxation is off (-Wl,--no-relax-gp): otherwise only the unit whose small variables
#   happen to lie within 2 KB of gp would reach them through gp, and faults in gp would count
#   for that unit only. Without it no unit uses gp, so faults in gp are masked in every unit.
#   Environment: SEED (default 1), START (default 0), EXTRA, CC, OPT as for rat_build.sh,
#                IMEM_KB / DMEM_KB to force the memory sizes (default: the smallest that fit)
set -euo pipefail
NV=$(cd "${1:?NEORV32 folder}" && pwd)
RUNS=${2:?number of runs}
OUT=${3:?output folder}
MODE=${4:?sim or board}
shift 4
[ $# -ge 1 ] || { echo "no units given"; exit 1; }
TOOLS=$(cd "$(dirname "$0")" && pwd)
SEED=${SEED:-1}
START=${START:-0}
CC=${CC:-riscv-none-elf-gcc}
OPT=${OPT:--Os}
EXTRA=${EXTRA-}
MARCH=rv32im_zicsr_zifencei
mkdir -p "$OUT"
OUT=$(cd "$OUT" && pwd)
BUILD="$OUT/build"
rm -rf "$BUILD" && mkdir -p "$BUILD"
APPFLAGS="-march=$MARCH -mabi=ilp32 -Os -Wall -ffunction-sections -fdata-sections -mno-fdiv -mstrict-align -mbranch-cost=10 -ffp-contract=off -g"
NEED_IMEM=0; NEED_DMEM=0
UNIT_OBJS=""; DECL=""; TABLE=""; LABELS=""
k=0
for spec in "$@"; do
  IFS='=' read -r LABEL BDIR FFILE <<< "$spec"
  [ -n "${LABEL:-}" ] && [ -n "${BDIR:-}" ] && [ -n "${FFILE:-}" ] ||
    { echo "bad unit '$spec': use label=bench_dir=flags_file (or - for the reference)"; exit 1; }
  case " $LABELS " in *" $LABEL "*) echo "label $LABEL used twice"; exit 1;; esac
  LABELS="$LABELS $LABEL"
  FLAGS=""
  if [ "$FFILE" != "-" ]; then
    [ -f "$FFILE" ] || { echo "unit $LABEL: no flags file $FFILE"; exit 1; }
    FLAGS=$(tr -d '\r' < "$FFILE")
  fi
  U="$OUT/$LABEL"
  rm -rf "$U" && mkdir -p "$U"
  cp -r "$(cd "$BDIR" && pwd)" "$U/src"
  rm -rf "$U/src/build"
  echo "$FLAGS" > "$U/flags.txt"
  IMEM_KB_SAVE=${IMEM_KB-}; DMEM_KB_SAVE=${DMEM_KB-}
  OTHER_SRC=""; IMEM_KB=32; DMEM_KB=8; KERNEL_CFLAGS=""; KERNEL_CFLAGS_GCC=""; SHARE_RW=""
  source "$U/src/bench.conf"
  IMEM_KB_U=$IMEM_KB; DMEM_KB_U=$DMEM_KB
  IMEM_KB=$IMEM_KB_SAVE; DMEM_KB=$DMEM_KB_SAVE
  [ $IMEM_KB_U -gt $NEED_IMEM ] && NEED_IMEM=$IMEM_KB_U
  [ $DMEM_KB_U -gt $NEED_DMEM ] && NEED_DMEM=$DMEM_KB_U
  INC="-I$U/src -I$TOOLS -I$NV/sw/lib/include"
  # the critical file, with this unit's RAT flags (as in rat_build.sh)
  if [[ "$(basename "$CC")" == clang* ]]; then
    NEWLIB_INC="$(dirname "$(command -v riscv-none-elf-gcc)")/../riscv-none-elf/include"
    KFLAGS="--target=riscv32-unknown-elf -march=${KMARCH:-rv32im} -mabi=ilp32 $OPT -ffreestanding -ffunction-sections -fdata-sections -isystem $NEWLIB_INC"
  else
    KFLAGS="-march=$MARCH -mabi=ilp32 $OPT -ffunction-sections -fdata-sections $KERNEL_CFLAGS_GCC"
  fi
  if ! $CC $KFLAGS $KERNEL_CFLAGS $EXTRA $FLAGS $INC -c "$U/src/$KERNEL_SRC" -o "$U/kernel_rat.o" 2> "$U/kernel_rat.err"; then
    echo "unit $LABEL: COMPILE_FAIL: $(grep -m1 -i error "$U/kernel_rat.err")"; exit 3
  fi
  [[ "$(basename "$CC")" == clang* ]] && riscv-none-elf-objcopy --remove-section .riscv.attributes "$U/kernel_rat.o"
  riscv-none-elf-objdump -d "$U/kernel_rat.o" > "$U/kernel_rat.dis"
  echo -n "[$LABEL] "; python3 "$TOOLS/regs_used.py" "$U/kernel_rat.dis" "$KERNEL_FUNC"
  # the rest of the benchmark, compiled as the single-campaign build compiles it
  OBJS="$U/kernel_rat.o"
  for s in bench.c $OTHER_SRC; do
    riscv-none-elf-gcc $APPFLAGS $EXTRA $INC -c "$U/src/$s" -o "$U/${s%.*}.o"
    OBJS="$OBJS $U/${s%.*}.o"
  done
  # large read-only tables become shared between the units of the same benchmark (share_ro.py)
  SHARE_RW="$SHARE_RW" python3 "$TOOLS/share_ro.py" "$U" "$(basename "$(cd "$BDIR" && pwd)")" $OBJS
  # one object per unit, every symbol it defines renamed u<k>_...
  riscv-none-elf-ld -r -o "$U/unit.o" $OBJS
  # weak symbols (type W/V) are not renamed: all units share one copy (e.g. cifar10's weights)
  riscv-none-elf-nm -g --defined-only "$U/unit.o" | awk -v p="u${k}_" '$2 != "W" && $2 != "V" {print $3, p $3}' > "$U/rename.txt"
  riscv-none-elf-objcopy --redefine-syms="$U/rename.txt" "$U/unit.o"
  UNIT_OBJS="$UNIT_OBJS $U/unit.o"
  DECL="${DECL}extern const char *u${k}_bench_name; void u${k}_bench_init(void); void u${k}_bench_run(void); int u${k}_bench_check(void);
"
  TABLE="${TABLE}  {&u${k}_bench_name, u${k}_bench_init, u${k}_bench_run, u${k}_bench_check, \"$LABEL\"},
"
  k=$((k + 1))
done
N=$k
# a shared table must have the same contents in every unit that defines it
if for l in $LABELS; do cat "$OUT/$l/shared_ro.txt"; done | sort -u | awk '{n[$1]++} END{for (k in n) if (n[k] > 1) {print k; bad=1}; exit bad}'; then :; else
  echo "shared read-only tables differ between units (listed above): not linked"; exit 1
fi
{
  echo "/* generated by fi_multi.sh: the units of this image, in campaign order */"
  echo "#include <stdint.h>"
  echo "typedef struct { const char *const *name; void (*init)(void); void (*run)(void); int (*check)(void); const char *label; } fi_unit_t;"
  echo -n "$DECL"
  echo "const fi_unit_t fi_units[$N] = {"
  echo -n "$TABLE"
  echo "};"
} > "$BUILD/fi_units.c"
cp "$TOOLS/fi_main.c" "$BUILD/"

link() {   # link() <imem KB> <dmem KB>
  make -s -C "$BUILD" -f "$TOOLS/app.mk" NEORV32_HOME="$NV" MARCH=$MARCH IMEM_KB=$1 DMEM_KB=$2 RAM_RESERVE=1024 \
       APP_SRC="$BUILD/fi_main.c $BUILD/fi_units.c" APP_INC="-I $TOOLS" APP_OBJ="$UNIT_OBJS" \
       USER_FLAGS+="$EXTRA -DFI_NUNITS=$N -DFI_RUNS=$RUNS -DFI_SEED=$SEED -DFI_START=$START -Wl,--no-relax-gp" \
       clean_all image > "$BUILD/make.log" 2>&1 || { cat "$BUILD/make.log"; exit 1; }
}
pow2() { local v=1; while [ $v -lt $1 ]; do v=$((v * 2)); done; echo $v; }
if [ -z "${IMEM_KB-}" ] || [ -z "${DMEM_KB-}" ]; then
  link 1024 512                       # measure
  read -r TEXT DATA BSS _ < <(riscv-none-elf-size "$BUILD/main.elf" | tail -1)
  ROM=$(( (TEXT + DATA + 1023) / 1024 ))
  RAM=$(( (DATA + BSS + 1024 + 2048 + 1023) / 1024 ))   # + injector area + 2 KB for main's stack
  [ -z "${IMEM_KB-}" ] && { IMEM_KB=$(pow2 $ROM); [ $IMEM_KB -lt $NEED_IMEM ] && IMEM_KB=$NEED_IMEM; }
  [ -z "${DMEM_KB-}" ] && { DMEM_KB=$(pow2 $RAM); [ $DMEM_KB -lt $NEED_DMEM ] && DMEM_KB=$NEED_DMEM; }
fi
link $IMEM_KB $DMEM_KB
cp "$BUILD/neorv32_imem_image.vhd" "$BUILD/main.elf" "$OUT/"
echo "$IMEM_KB $DMEM_KB" > "$OUT/mem_kb.txt"
riscv-none-elf-size "$OUT/main.elf" | tail -1
echo "$N units:$LABELS   runs $RUNS each, seed $SEED"
echo "Memory: IMEM ${IMEM_KB} KB, DMEM ${DMEM_KB} KB  (bitstream: IMEM_SIZE => ${IMEM_KB}*1024, DMEM_SIZE => ${DMEM_KB}*1024 or more)"
# Block RAM in the PYNQ-ZU design (measured with report_utilization): the IMEM ROM is sized by
# the program image rounded up to a power of two, not by IMEM_SIZE, and takes one RAMB36 per 2 KB;
# DMEM takes one RAMB36 per 4 KB. The Pblock NEORV32 has 36 RAMB36 tiles.
read -r TX DT _ < <(riscv-none-elf-size "$OUT/main.elf" | tail -1)
ROMKB=$(pow2 $(( (TX + DT + 1023) / 1024 )))
TILES=$(( ROMKB / 2 + DMEM_KB / 4 ))
LIM=${BRAM_TILES:-36}   # 36 with the Pblock NEORV32; 144 (the whole XCZU5EG) without it
echo "Block RAM (PYNQ-ZU design): ROM ${ROMKB} KB -> $((ROMKB / 2)) RAMB36, DMEM ${DMEM_KB} KB -> $((DMEM_KB / 4)) RAMB36: $TILES of $LIM$([ $TILES -gt $LIM ] && echo '  -> TOO LARGE, split the units')"
if [ "$MODE" = "sim" ]; then
  "$TOOLS/../sim/ghdl_sim.sh" "$NV" "$OUT/neorv32_imem_image.vhd" "$OUT/sim_work" \
      --imem $((IMEM_KB * 1024)) --dmem $((DMEM_KB * 1024)) --stop 100000ms > "$OUT/fi.log"
  rm -rf "$OUT/sim_work"
  python3 "$TOOLS/fi_split.py" "$OUT/fi.log" "$OUT"
else
  echo "Program image: $OUT/neorv32_imem_image.vhd (copy it to <neorv32>/rtl/core/ for Vivado)"
fi
