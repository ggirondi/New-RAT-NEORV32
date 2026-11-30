#!/usr/bin/env bash
# Run one fault-injection campaign in simulation as several parts at the same time, then merge.
#
#   tools/fi_parallel.sh <bench dir> <NEORV32_HOME> "<flags or empty>" <runs> <parts> <out dir>
#
# Part k does runs [k*runs/parts, (k+1)*runs/parts) with the same seed, so the merged log holds
# exactly the runs of one campaign of <runs> runs. Use as many parts as the PC has free cores
# (nproc). Merged log: <out dir>/fi.log, then: python3 tools/fi_report.py <out dir>/fi.log
# Environment as for fi_campaign.sh (SEED, CC, OPT, EXTRA).
set -euo pipefail
BENCH=$1; NV=$2; FLAGS=$3; RUNS=$4; PARTS=$5; OUT=$6
TOOLS=$(cd "$(dirname "$0")" && pwd)
mkdir -p "$OUT"
for k in $(seq 0 $((PARTS - 1))); do
  S=$((k * RUNS / PARTS)); E=$(((k + 1) * RUNS / PARTS))
  START=$S "$TOOLS/fi_campaign.sh" "$BENCH" "$NV" "$FLAGS" "$E" "$OUT/part$k" sim > "$OUT/part$k.out" 2>&1 &
  echo "part $k: runs $S-$((E - 1)) started"
done
wait
grep -h "FIBENCH" "$OUT"/part0/fi.log | head -1 > "$OUT/fi.log"
for k in $(seq 0 $((PARTS - 1))); do grep -h "UART: FI " "$OUT/part$k/fi.log" >> "$OUT/fi.log" || true; done
cp "$OUT/part0/flags.txt" "$OUT/" 2>/dev/null || true
echo "merged $(grep -c 'FI ' "$OUT/fi.log") runs into $OUT/fi.log"
python3 "$TOOLS/fi_report.py" "$OUT/fi.log"
