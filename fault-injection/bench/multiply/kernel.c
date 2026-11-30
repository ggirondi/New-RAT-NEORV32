/* RAT critical file: the original multiply program (original.c, unchanged), with its main()
   renamed. Every function in it is restricted by the -ffixed flags. */
#include "legacy_shim.h"
#define main legacy_main
#include "original.c"
#undef main

void legacy_reset(void) { legacy_heap_reset(); }   /* mul[][] is fully rewritten by every run */
