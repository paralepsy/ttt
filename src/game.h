#ifndef TTT_GAME_H
#define TTT_GAME_H

#include <stdbool.h>
#include <stddef.h>

#include "args.h"

typedef struct ttt_game {
  bool end;
  ttt_args args;
  uintmax_t * grid;
  uintmax_t len, row, col, winner;
} ttt_game;

void ttt_game_loop(ttt_game * game);

#endif
