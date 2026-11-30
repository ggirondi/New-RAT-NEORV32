/* RAT critical file: Dhrystone 2.1 as in neorv32_vhds: original.c (dhry_1 with main) and
   dhry_2.c in one file, so that every Proc_/Func_ is restricted by the -ffixed flags.
   original.c is the board program with its three GPIO writes removed (user mode has no access
   to the peripherals); nothing else changed. DHRY_ITERS is set in bench.conf. */
#include "legacy_shim.h"
/* the program brings its own strcmp, and its own memcpy for the structure copies
   (NOSTRUCTASSIGN): both are kept, under names that do not clash with the C library */
#undef strcmp
#undef memcpy
#define memcpy dhry_memcpy
#define main legacy_main
#include "original.c"
#undef main
#include "dhry_2.c"

void legacy_reset(void) { legacy_heap_reset(); }   /* main() initialises all globals itself */
