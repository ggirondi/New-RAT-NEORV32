/* Dijkstra shortest paths (the "dijkstra" program of neorv32_vhds), legacy port.
   Earlier golden output, with "|" in place of line breaks:
   12: 0 3|53: 1 6 4|21: 2 5|20: 3 1 6|14: 4 1 6 0|34: 5 2 1|41: 6 2
   Verified in GHDL (v13 flow): the program prints exactly LEGACY_EXPECTED. */
#define LEGACY_NAME     "dijkstra"
#define LEGACY_EXPECTED "12: 0 3|53: 1 6 4|21: 2 5|20: 3 1 6|14: 4 1 6 0|34: 5 2 1|41: 6 2 Done_Done"
