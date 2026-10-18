#include <inttypes.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#include "args.h"
#include "game.h"
#include "util.h"

int main(const int argc, const char * const * argv) {
  ttt_game game = {.args = ttt_args_parse(argc, argv)};
  game.len = snprintf(NULL, 0, "%" PRIuMAX "", game.args.players) + 2;
  game.grid = calloc(game.args.rows * game.args.cols, sizeof(uintmax_t));
  game.player_colors = calloc(game.args.players, sizeof(ttt_color));

  if (!game.grid || !game.player_colors)
    ttt_error("failed to allocate memory", game.args);

  unsigned int seed;
  if (getentropy(&seed, sizeof(seed)))
    seed = time(NULL) ^ getpid();
  srand(seed);

  for (uintmax_t p = 0; p < game.args.players; p++)
    game.player_colors[p] = ttt_color_random();

  while (1)
    ttt_game_loop(&game);
}
