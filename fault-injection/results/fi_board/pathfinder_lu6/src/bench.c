/* Rodinia Pathfinder on the embedded 64 x 32 grid (pf_input.h, made by gen_input.c). */
#include "bench.h"
#include "pathfinder_kernel.h"
#include "pf_input.h"

const char *bench_name = "pathfinder";
static int result[PF_COLS];
static int temp[PF_COLS];
static int *out;

void bench_init(void) {
  for (int j = 0; j < PF_COLS; j++) {   /* Rodinia init(): result = row 0 */
    result[j] = pf_wall[j];
    temp[j] = 0;
  }
  out = result;
}

void bench_run(void) {
  out = pathfinder_kernel(pf_wall, PF_ROWS, PF_COLS, result, temp);
}

int bench_check(void) {
  int bad = 0;
  for (int j = 0; j < PF_COLS; j++) {
    bad += (out[j] != pf_expected[j]);
  }
  return bad;
}

uint32_t bench_checksum(void) {
  uint32_t s = 0;
  for (int j = 0; j < PF_COLS; j++) {
    s += (uint32_t)out[j];
  }
  return s;
}
