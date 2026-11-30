/* The CMSIS-NN CIFAR-10 example network (CMSIS_5 5.7.0, arm_nnexamples_cifar10.cpp), as a function.
   Layers: conv 5x5 3->32, ReLU, max-pool 3x3/2, conv 5x5 32->16, ReLU, max-pool, conv 5x5 16->32,
   ReLU, max-pool, fully connected 512->10, softmax. Weights and image from the example, unchanged. */
#include <stdint.h>
#include "arm_math.h"
#include "arm_nnfunctions.h"
#include "arm_nnexamples_cifar10_parameter.h"
#include "arm_nnexamples_cifar10_weights.h"
#include "arm_nnexamples_cifar10_inputs.h"

/* The example keeps the weights in RAM; here they are const (program memory, read-only).
   Weights, image and buffers are weak symbols: in a multi-campaign image (tools/fi_multi.sh)
   all units of this benchmark then share one copy (the units run one after the other and
   bench_init clears the buffers), instead of one copy per unit. */
#define CIFAR_SHARED __attribute__((weak))
CIFAR_SHARED const q7_t conv1_wt[CONV1_IM_CH * CONV1_KER_DIM * CONV1_KER_DIM * CONV1_OUT_CH] = CONV1_WT;
CIFAR_SHARED const q7_t conv1_bias[CONV1_OUT_CH] = CONV1_BIAS;
CIFAR_SHARED const q7_t conv2_wt[CONV2_IM_CH * CONV2_KER_DIM * CONV2_KER_DIM * CONV2_OUT_CH] = CONV2_WT;
CIFAR_SHARED const q7_t conv2_bias[CONV2_OUT_CH] = CONV2_BIAS;
CIFAR_SHARED const q7_t conv3_wt[CONV3_IM_CH * CONV3_KER_DIM * CONV3_KER_DIM * CONV3_OUT_CH] = CONV3_WT;
CIFAR_SHARED const q7_t conv3_bias[CONV3_OUT_CH] = CONV3_BIAS;
CIFAR_SHARED const q7_t ip1_wt[IP1_DIM * IP1_OUT] = IP1_WT;
CIFAR_SHARED const q7_t ip1_bias[IP1_OUT] = IP1_BIAS;
CIFAR_SHARED const uint8_t image_data[CONV1_IM_CH * CONV1_IM_DIM * CONV1_IM_DIM] = IMG_DATA;

CIFAR_SHARED q7_t col_buffer[2 * 5 * 5 * 32 * 2];
CIFAR_SHARED q7_t scratch_buffer[32 * 32 * 10 * 4];

/* one inference: logits = fully-connected output, probs = softmax (the example's output_data) */
static void cifar10_infer(q7_t *logits, q7_t *probs) {
  q7_t *img_buffer1 = scratch_buffer;
  q7_t *img_buffer2 = img_buffer1 + 32 * 32 * 32;
  int mean_data[3] = INPUT_MEAN_SHIFT;
  unsigned int scale_data[3] = INPUT_RIGHT_SHIFT;
  for (int i = 0; i < 32 * 32 * 3; i += 3) {
    img_buffer2[i]   = (q7_t)__SSAT(((((int)image_data[i]   - mean_data[0]) << 7) + (0x1 << (scale_data[0] - 1))) >> scale_data[0], 8);
    img_buffer2[i+1] = (q7_t)__SSAT(((((int)image_data[i+1] - mean_data[1]) << 7) + (0x1 << (scale_data[1] - 1))) >> scale_data[1], 8);
    img_buffer2[i+2] = (q7_t)__SSAT(((((int)image_data[i+2] - mean_data[2]) << 7) + (0x1 << (scale_data[2] - 1))) >> scale_data[2], 8);
  }
  arm_convolve_HWC_q7_RGB(img_buffer2, CONV1_IM_DIM, CONV1_IM_CH, conv1_wt, CONV1_OUT_CH, CONV1_KER_DIM, CONV1_PADDING,
                          CONV1_STRIDE, conv1_bias, CONV1_BIAS_LSHIFT, CONV1_OUT_RSHIFT, img_buffer1, CONV1_OUT_DIM,
                          (q15_t *)col_buffer, NULL);
  arm_relu_q7(img_buffer1, CONV1_OUT_DIM * CONV1_OUT_DIM * CONV1_OUT_CH);
  arm_maxpool_q7_HWC(img_buffer1, CONV1_OUT_DIM, CONV1_OUT_CH, POOL1_KER_DIM, POOL1_PADDING, POOL1_STRIDE,
                     POOL1_OUT_DIM, NULL, img_buffer2);
  arm_convolve_HWC_q7_fast(img_buffer2, CONV2_IM_DIM, CONV2_IM_CH, conv2_wt, CONV2_OUT_CH, CONV2_KER_DIM,
                           CONV2_PADDING, CONV2_STRIDE, conv2_bias, CONV2_BIAS_LSHIFT, CONV2_OUT_RSHIFT, img_buffer1,
                           CONV2_OUT_DIM, (q15_t *)col_buffer, NULL);
  arm_relu_q7(img_buffer1, CONV2_OUT_DIM * CONV2_OUT_DIM * CONV2_OUT_CH);
  arm_maxpool_q7_HWC(img_buffer1, CONV2_OUT_DIM, CONV2_OUT_CH, POOL2_KER_DIM, POOL2_PADDING, POOL2_STRIDE,
                     POOL2_OUT_DIM, col_buffer, img_buffer2);
  arm_convolve_HWC_q7_fast(img_buffer2, CONV3_IM_DIM, CONV3_IM_CH, conv3_wt, CONV3_OUT_CH, CONV3_KER_DIM,
                           CONV3_PADDING, CONV3_STRIDE, conv3_bias, CONV3_BIAS_LSHIFT, CONV3_OUT_RSHIFT, img_buffer1,
                           CONV3_OUT_DIM, (q15_t *)col_buffer, NULL);
  arm_relu_q7(img_buffer1, CONV3_OUT_DIM * CONV3_OUT_DIM * CONV3_OUT_CH);
  arm_maxpool_q7_HWC(img_buffer1, CONV3_OUT_DIM, CONV3_OUT_CH, POOL3_KER_DIM, POOL3_PADDING, POOL3_STRIDE,
                     POOL3_OUT_DIM, col_buffer, img_buffer2);
  arm_fully_connected_q7_opt(img_buffer2, ip1_wt, IP1_DIM, IP1_OUT, IP1_BIAS_LSHIFT, IP1_OUT_RSHIFT, ip1_bias,
                             logits, (q15_t *)img_buffer1);
  arm_softmax_q7(logits, 10, probs);
}
