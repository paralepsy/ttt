#ifndef TTT_ARGS_H
#define TTT_ARGS_H

#include <stdbool.h>
#include <stdint.h>

#ifndef TTT_VERSION
  #error "TTT_VERSION is not defined"
#endif

typedef struct ttt_args {
  bool left_gravity, right_gravity, up_gravity, down_gravity, color;
  uintmax_t rows, cols, win, players;
  const char * symbol;
} ttt_args;

ttt_args ttt_args_parse(const int argc, const char * const * argv);

#endif
