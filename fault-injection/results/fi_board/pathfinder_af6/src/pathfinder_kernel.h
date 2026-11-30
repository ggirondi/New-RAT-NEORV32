/*
 * Rodinia Pathfinder kernel, single-threaded, for bare-metal NEORV32.
 * Kept in its own file so RAT can restrict its registers without touching the rest.
 */
#ifndef PATHFINDER_KERNEL_H
#define PATHFINDER_KERNEL_H

/*
 * Dynamic programming over a rows x cols grid: for each row t+1, every cell n gets
 * wall[t+1][n] + min(previous[n-1], previous[n], previous[n+1]).
 *
 * wall   : rows*cols grid, row-major (input, read only)
 * result : cols values; on entry must hold row 0 of wall, used as one buffer
 * temp   : cols values of scratch space
 * returns: pointer to the buffer (result or temp) holding the final row
 */
int *pathfinder_kernel(const int *wall, int rows, int cols, int *result, int *temp);

#endif
