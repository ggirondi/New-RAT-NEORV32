/* RAT critical file for TACLeBench matrix1: the original matrix1.c (unchanged), with its main()
   renamed, plus an accessor for the output array. Every function in it is restricted. */
#define main tacle_matrix1_original_main
#include "matrix1.c"
#undef main

const int *tacle_output(void) { return matrix1_C; }
