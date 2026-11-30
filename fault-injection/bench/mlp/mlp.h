/*
 * Tiny int8 MLP (MNIST, 14x14 input). Integer-only: needs just RV32I (+M for speed).
 * No libc, no malloc, no floating point.
 */
#ifndef MLP_H
#define MLP_H
#include <stdint.h>

#define MLP_NUM_INPUTS 196
#define MLP_NUM_CLASSES 10

/* 28x28 MNIST image (uint8, row-major) -> 14x14 by 2x2 average pooling. */
void mlp_pool_28_to_14(const uint8_t *img28, uint8_t *img14);

/* Runs the network on a 14x14 image; writes 10 int32 logits; returns the predicted digit. */
int mlp_forward(const uint8_t *img14, int32_t *logits);

#ifdef FI_ENABLE
/* Called with the hidden-layer activations (uint8, MLP_HIDDEN values) before layer 2.
 * Implement it to inject faults, e.g. a neuron stuck at a value. */
void mlp_fi_hook(uint8_t *hidden, int n);
#endif

#endif
