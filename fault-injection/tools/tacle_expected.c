/* Runs a TACLeBench program on the PC and prints its output array as expected.h */
#include <stdio.h>
#include "bench_def.h"
void TACLE_INIT(void);
void TACLE_MAIN(void);
int  TACLE_RETURN(void);
const int *tacle_output(void);
int main(void) {
  TACLE_INIT();
  TACLE_MAIN();
  const int *o = tacle_output();
  printf("/* Output of %s run on the PC (tools/tacle_expected.sh); self-check %s */\n",
         TACLE_NAME, TACLE_RETURN() == 0 ? "passed" : "FAILED");
  printf("static const int tacle_expected[%d] = {", TACLE_OUT_LEN);
  for (int i = 0; i < TACLE_OUT_LEN; i++) {
    printf("%s%d", i == 0 ? "\n  " : (i % 10) ? ", " : ",\n  ", o[i]);
  }
  printf("\n};\n");
  return TACLE_RETURN();
}
