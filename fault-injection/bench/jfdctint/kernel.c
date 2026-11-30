/* RAT critical file for TACLeBench jfdctint: the original jfdctint.c (unchanged), with its main()
   renamed, plus an accessor for the output array. Every function in it is restricted. */
#define main tacle_jfdctint_original_main
#include "jfdctint.c"
#undef main

const int *tacle_output(void) { return jfdctint_data; }
