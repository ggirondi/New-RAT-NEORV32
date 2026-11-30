/* RAT critical file: the original dijkstra program (original.c, unchanged), with its main()
   renamed. Every function in it is restricted by the -ffixed flags. malloc/free come from the
   shim's heap, which is reset before every run. */
#include "legacy_shim.h"
#define main legacy_main
#include "original.c"
#undef main

void legacy_reset(void) {
  legacy_heap_reset();
  qHead = NULL;           /* the queue is empty at program start; a faulty run can leave it not */
  g_qCount = 0;
}
