#!/usr/bin/env bash
# Build (and optionally simulate) a fault-injection campaign for one benchmark.
#
#   tools/fi_campaign.sh <bench dir> <NEORV32_HOME> "<-ffixed-x flags or empty>" <runs> <out dir> [sim|board]
#
#   sim    run the campaign in GHDL; the UART output goes to <out dir>/fi.log (slow: about
#          10,000 simulated cycles per second, so keep the run count small)
#   board  (default) build only; <out dir>/neorv32_imem_image.vhd is the program for the
#          bitstream (rat_soc / rat_soc_pynqzu with CLINT and watchdog). Capture the UART
#          output to a file and analyse it with tools/fi_report.py
#   Environment: SEED (default 1), EXTRA (e.g. -DUART_SETUP_4ARGS), CC, OPT as for rat_build.sh
#                START (default 0): first run of this part; <runs> is the END index (exclusive).
#                Parts of one campaign can run at the same time, see tools/fi_parallel.sh
#
# Use the same SEED and run count for the reference and the RAT build: run i then injects the
# same register bit at the same fraction of the kernel's run time in both.
set -euo pipefail
BENCH=$(cd "${1:?benchmark folder}" && pwd)
NV=$(cd "${2:?NEORV32 folder}" && pwd)
FLAGS=${3-}
RUNS=${4:?number of runs}
OUT=${5:?output folder}
MODE=${6:-board}
TOOLS=$(cd "$(dirname "$0")" && pwd)
SEED=${SEED:-1}
START=${START:-0}
mkdir -p "$OUT"
OUT=$(cd "$OUT" && pwd)
rm -rf "$OUT/src" && cp -r "$BENCH" "$OUT/src"           # private copy: builds do not collide
rm -rf "$OUT/src/build"
MAIN=fi_main.c EXTRA="${EXTRA-} -DFI_RUNS=$RUNS -DFI_SEED=$SEED -DFI_START=$START" \
  "$TOOLS/rat_build.sh" "$OUT/src" "$NV" "$FLAGS" image
cp "$OUT/src/neorv32_imem_image.vhd" "$OUT/src/main.elf" "$OUT/src/kernel_rat.dis" "$OUT/"
echo "$FLAGS" > "$OUT/flags.txt"
source "$OUT/src/bench.conf"
if [ "$MODE" = "sim" ]; then
  "$TOOLS/../sim/ghdl_sim.sh" "$NV" "$OUT/neorv32_imem_image.vhd" "$OUT/sim_work" \
      --imem $((IMEM_KB * 1024)) --dmem $((DMEM_KB * 1024)) --stop 100000ms > "$OUT/fi.log"
  rm -rf "$OUT/sim_work"
  python3 "$TOOLS/fi_report.py" "$OUT/fi.log"
else
  echo "Program image: $OUT/neorv32_imem_image.vhd (copy it to <neorv32>/rtl/core/ for Vivado)"
fi
