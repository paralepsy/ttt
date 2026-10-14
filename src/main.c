#include <inttypes.h>
#include <stdio.h>

#include "args.h"

int main(const int argc, const char * const * argv) {
  ttt_args args = ttt_args_parse(argc, argv);
  printf("cols = %" PRIu64 ", rows = %" PRIu64 ", win = %" PRIu64 ", players = %" PRIu64 "\n",
         args.cols, args.rows, args.win, args.players);
  return 0;
}
