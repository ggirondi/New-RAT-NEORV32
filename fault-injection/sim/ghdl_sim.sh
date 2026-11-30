#!/usr/bin/env bash
# Simulate a NEORV32 program image with GHDL (no Vivado needed).
#
#   sim/ghdl_sim.sh <NEORV32_HOME> <neorv32_imem_image.vhd> <work dir> [options]
#     --trace           write the instruction trace (neorv32.tracer0.log in the work dir)
#     --imem <bytes>    IMEM size (default 32768)    --dmem <bytes>  DMEM size (default 8192)
#     --stop <time>     simulation time limit (default 2000ms = 2 million cycles at 1 MHz)
#
# Prints the program's UART lines ("UART: ...") and ends at the first line starting with
# PASS, FAIL or DONE. The full GHDL output is in <work dir>/sim.log.
# Install GHDL once with:  sudo apt install ghdl
set -euo pipefail
NEORV32_HOME=$(cd "${1:?NEORV32 folder}" && pwd)
IMAGE=$(readlink -f "${2:?program image (.vhd)}")
WORK=${3:?work directory}
shift 3
TRACE=false; IMEM=32768; DMEM=8192; STOP=2000ms
while [ $# -gt 0 ]; do
  case "$1" in
    --trace) TRACE=true ;;
    --imem) IMEM=$2; shift ;;
    --dmem) DMEM=$2; shift ;;
    --stop) STOP=$2; shift ;;
    *) echo "unknown option $1"; exit 2 ;;
  esac
  shift
done
SIM=$(cd "$(dirname "$0")" && pwd)
mkdir -p "$WORK"
cd "$WORK"

# NEORV32 library from the processor's own file list, with this program's image
LIST="$NEORV32_HOME/rtl/file_list_soc.f"
[ -f "$LIST" ] || { echo "missing $LIST"; exit 1; }
FILES=$(sed "s|NEORV32_RTL_PATH_PLACEHOLDER|$NEORV32_HOME/rtl|" "$LIST" |
        sed -E "s|^.*/core/neorv32_(imem\|application)_image\.vhd$|$IMAGE|")
rm -f ./*.cf
ghdl -a --std=08 --work=neorv32 $FILES
ghdl -a --std=08 --work=work "$SIM/rat_soc.vhd" "$SIM/rat_tb.vhd"
ghdl -e --std=08 --work=work rat_tb
ghdl -r --std=08 --work=work rat_tb --stop-time="$STOP" --ieee-asserts=disable \
     -gIMEM_SIZE="$IMEM" -gDMEM_SIZE="$DMEM" -gTRACE_EN="$TRACE" > sim.log 2>&1 || true
grep -o "UART: .*" sim.log || { echo "no UART output, see $WORK/sim.log"; exit 1; }
