#!/usr/bin/env bash
# Run a TACLeBench program on the PC and write its output to <bench dir>/expected.h
#   tools/tacle_expected.sh bench/matrix1
set -euo pipefail
B=$(cd "${1:?benchmark folder}" && pwd)
T=$(cd "$(dirname "$0")" && pwd)
gcc -O1 -w -I"$B" "$T/tacle_expected.c" "$B/kernel.c" -o /tmp/tacle_expected_$$
/tmp/tacle_expected_$$ > "$B/expected.h"
rm -f /tmp/tacle_expected_$$
head -1 "$B/expected.h"
