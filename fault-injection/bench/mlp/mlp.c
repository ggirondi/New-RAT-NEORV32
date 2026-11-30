#include "mlp.h"
#include "mlp_weights.h"

void mlp_pool_28_to_14(const uint8_t *img28, uint8_t *img14)
{
    for (int y = 0; y < 14; y++)
        for (int x = 0; x < 14; x++) {
            const uint8_t *p = img28 + (2 * y) * 28 + 2 * x;
            img14[y * 14 + x] = (uint8_t)((p[0] + p[1] + p[28] + p[29] + 2) >> 2);
        }
}

int mlp_forward(const uint8_t *img14, int32_t *logits)
{
    uint8_t hidden[MLP_HIDDEN];

    /* layer 1: int8 weights x uint8 inputs -> int32, ReLU, shift, saturate to uint8 */
    for (int j = 0; j < MLP_HIDDEN; j++) {
        const int8_t *w = mlp_w1 + j * MLP_IN;
        int32_t acc = mlp_b1[j];
        for (int i = 0; i < MLP_IN; i++)
            acc += (int32_t)w[i] * (int32_t)img14[i];
        if (acc < 0) acc = 0;
        acc >>= MLP_SHIFT1;
        hidden[j] = (uint8_t)(acc > 255 ? 255 : acc);
    }

#ifdef FI_ENABLE
    mlp_fi_hook(hidden, MLP_HIDDEN);
#endif

    /* layer 2: int32 logits */
    int best = 0;
    for (int k = 0; k < MLP_OUT; k++) {
        const int8_t *w = mlp_w2 + k * MLP_HIDDEN;
        int32_t acc = mlp_b2[k];
        for (int j = 0; j < MLP_HIDDEN; j++)
            acc += (int32_t)w[j] * (int32_t)hidden[j];
        logits[k] = acc;
        if (acc > logits[best]) best = k;
    }
    return best;
}
