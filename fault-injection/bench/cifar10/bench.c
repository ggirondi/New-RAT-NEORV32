/* CIFAR-10 CNN of the CMSIS-NN example (the network of the RAT TNS 2023 paper): one inference on
   the example image. RAT restricts the first convolution, arm_convolve_HWC_q7_RGB (as in the paper);
   faults are injected over the whole inference. Correct = the 10 logits and the 10 softmax outputs
   equal the PC result (expected.h). */
#include "bench.h"
#include "cifar10_net.h"
#include "expected.h"

const char *bench_name = "cifar10";
static q7_t logits[10], probs[10];

void bench_init(void) {
  for (int k = 0; k < 10; k++) {
    logits[k] = 0;
    probs[k] = 0;
  }
  for (unsigned k = 0; k < sizeof(scratch_buffer); k++) scratch_buffer[k] = 0;
  for (unsigned k = 0; k < sizeof(col_buffer); k++) col_buffer[k] = 0;
}

void bench_run(void) {
  cifar10_infer(logits, probs);
}

int bench_check(void) {
  int bad = 0;
  for (int k = 0; k < 10; k++) {
    bad += (logits[k] != expected_logits[k]) + (probs[k] != expected_probs[k]);
  }
  return bad;
}

uint32_t bench_checksum(void) {
  uint32_t s = 0;
  for (int k = 0; k < 10; k++) s = s * 31u + (uint8_t)logits[k];
  return s;
}
