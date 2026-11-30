/* RAT critical file for TACLeBench bsort: the original bsort.c (unchanged), with its main()
   renamed, plus an accessor for the output array. Every function in it is restricted. */
#define main tacle_bsort_original_main
#include "bsort.c"
#undef main

const int *tacle_output(void) { return bsort_Array; }
