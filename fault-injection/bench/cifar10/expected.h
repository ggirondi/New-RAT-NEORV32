/* Output of the network on the example image, computed on the PC with the same C code
   (gcc, CMSIS-NN plain C path). Class 8 = ship. */
static const q7_t expected_logits[10] = {3, 19, -7, -6, -10, -16, -4, -15, 27, 8};
static const q7_t expected_probs[10] = {0, 0, 0, 0, 0, 0, 0, 0, 127, 0};
#define EXPECTED_CLASS 8
