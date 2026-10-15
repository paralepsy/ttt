#include <inttypes.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

#include "args.h"
#include "game.h"
#include "util.h"

int main(const int argc, const char * const * argv) {
  ttt_game game = {.args = ttt_args_parse(argc, argv)};
  game.len = snprintf(NULL, 0, "%" PRIuMAX "", game.args.players);
  game.grid = calloc(game.args.rows * game.args.cols, sizeof(uintmax_t));
  if (!game.grid) {
    TTT_ERROR("failed to allocate memory for grid");
  }

  while (1) {
    ttt_game_loop(&game);
  }

  return 0;
}
