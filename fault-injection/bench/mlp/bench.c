/* int8 MLP: one inference on test image BENCH_TEST, logits compared with the Python integer model. */
#include "bench.h"
#include "mlp.h"
#include "test_vectors.h"

#ifndef BENCH_TEST
#define BENCH_TEST 0
#endif

const char *bench_name = "mlp";
static int32_t logits[MLP_NUM_CLASSES];
static volatile int pred;

void bench_init(void) {
  for (int k = 0; k < MLP_NUM_CLASSES; k++) {
    logits[k] = 0;
  }
  pred = -1;
}

void bench_run(void) {
  pred = mlp_forward(test_inputs[BENCH_TEST], logits);
}

int bench_check(void) {
  int bad = 0;   /* correct = same logits as the integer model on the PC */
  for (int k = 0; k < MLP_NUM_CLASSES; k++) {
    bad += (logits[k] != test_logits[BENCH_TEST][k]);
  }
  return bad;
}

uint32_t bench_checksum(void) {
  uint32_t s = 0;
  for (int k = 0; k < MLP_NUM_CLASSES; k++) {
    s += (uint32_t)logits[k];
  }
  return s;
}
