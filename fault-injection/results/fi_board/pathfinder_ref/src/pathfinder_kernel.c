/*
 * Rodinia 3.1 Pathfinder, openmp/pathfinder/pathfinder.cpp, function run():
 * the same loop with the OpenMP pragma removed (one core), the buffer swap kept, and
 * wall[t+1][n] written as wall[(t+1)*cols + n] because the grid is one flat array.
 */
#include "pathfinder_kernel.h"

#define MIN(a, b) ((a) <= (b) ? (a) : (b))

int *pathfinder_kernel(const int *wall, int rows, int cols, int *result, int *temp)
{
    int *src = temp, *dst = result, *swap;
    int min;

    for (int t = 0; t < rows - 1; t++) {
        swap = src;
        src = dst;
        dst = swap;
        /* original: #pragma omp parallel for private(min) */
        for (int n = 0; n < cols; n++) {
            min = src[n];
            if (n > 0)
                min = MIN(min, src[n - 1]);
            if (n < cols - 1)
                min = MIN(min, src[n + 1]);
            dst[n] = wall[(t + 1) * cols + n] + min;
        }
    }
    return dst;
}
