#include <inttypes.h>
#include <stdio.h>

#include "args.h"

int main(const int argc, const char * const * argv) {
  ttt_args args = ttt_args_parse(argc, argv);
  printf("width = %" PRIu64 ", height = %" PRIu64 ", win = %" PRIu64 "\n",
         args.width, args.height, args.win);
  return 0;
}
