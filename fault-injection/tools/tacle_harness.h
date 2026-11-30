/*
 * bench.c for a TACLeBench program. The program's own files are untouched; kernel.c includes
 * them (with their main() renamed) and adds tacle_output(), which returns the output array.
 * bench_def.h names the program's functions:
 *   TACLE_NAME "..."  TACLE_INIT  TACLE_MAIN  TACLE_RETURN  TACLE_OUT_LEN
 * expected.h holds the output of the same program run on the PC (tools/tacle_expected.sh).
 */
#include "bench.h"
#include "bench_def.h"
#include "expected.h"

void TACLE_INIT(void);
void TACLE_MAIN(void);
int  TACLE_RETURN(void);
const int *tacle_output(void);

const char *bench_name = TACLE_NAME;

void bench_init(void) { TACLE_INIT(); }
void bench_run(void)  { TACLE_MAIN(); }

int bench_check(void) {
  const int *out = tacle_output();
  int bad = 0;
  for (int i = 0; i < TACLE_OUT_LEN; i++) {
    bad += (out[i] != tacle_expected[i]);
  }
  return bad + (TACLE_RETURN() != 0);   /* plus the benchmark's own self-check */
}

uint32_t bench_checksum(void) {
  const int *out = tacle_output();
  uint32_t s = 0;
  for (int i = 0; i < TACLE_OUT_LEN; i++) {
    s += (uint32_t)out[i];
  }
  return s;
}
