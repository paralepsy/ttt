#include "game.h"

#include <inttypes.h>
#include <stdint.h>
#include <stdlib.h>

#include "util.h"

#define TTT_GAME_GET(GAME, ROW, COL)                                           \
  (GAME)->grid[(ROW) * (GAME)->args.cols + (COL)]
#define TTT_GAME_SET(GAME, ROW, COL, NEW)                                      \
  (GAME)->grid[(ROW) * (GAME)->args.cols + (COL)] = (NEW)

void ttt_game_print(ttt_game * game) {
  for (uintmax_t c = 0; c < game->args.cols; c++) {
    if (!c)
      TTT_PUTSTR("┌");
    for (uintmax_t l = 0; l < game->len; l++)
      TTT_PUTSTR("─");
    if (c < game->args.cols - 1)
      TTT_PUTSTR("┬");
    else
      TTT_PUTSTR("┐\n");
  }

  for (uintmax_t r = 0; r < game->args.rows; r++) {
    TTT_PUTSTR("│");

    for (uintmax_t c = 0; c < game->args.cols; c++) {
      if (!TTT_GAME_GET(game, r, c))
        for (uintmax_t l = 0; l < game->len; l++)
          putchar(' ');
      else
        printf("%*" PRIuMAX "", (int)game->len, TTT_GAME_GET(game, r, c));
      TTT_PUTSTR("│");
    }

    putchar('\n');

    if (r < game->args.rows - 1) {
      for (uintmax_t c = 0; c < game->args.cols; c++) {
        if (!c)
          TTT_PUTSTR("├");
        for (uintmax_t l = 0; l < game->len; l++)
          TTT_PUTSTR("─");
        if (c < game->args.cols - 1)
          TTT_PUTSTR("┼");
        else
          TTT_PUTSTR("┤\n");
      }
    } else {
      for (uintmax_t c = 0; c < game->args.cols; c++) {
        if (!c)
          TTT_PUTSTR("└");
        for (uintmax_t l = 0; l < game->len; l++)
          TTT_PUTSTR("─");
        if (c < game->args.cols - 1)
          TTT_PUTSTR("┴");
        else
          TTT_PUTSTR("┘\n");
      }
    }
  }
}

void ttt_game_check(ttt_game * game) {
  static const int8_t dr[] = {0, 1, 1, 1};
  static const int8_t dc[] = {1, 0, 1, -1};
  static uintmax_t count = 0;
  static uintmax_t player = 0;

  for (uintmax_t r = 0; r < game->args.rows; r++) {
    for (uintmax_t c = 0; c < game->args.cols; c++) {
      player = TTT_GAME_GET(game, r, c);
      if (!player)
        continue;

      for (uint8_t d = 0; d < 4; d++) {
        count = 1;

        for (uintmax_t w = 1; w < game->args.win; w++) {
          ptrdiff_t nr = (ptrdiff_t)r + dr[d] * (ptrdiff_t)w;
          ptrdiff_t nc = (ptrdiff_t)c + dc[d] * (ptrdiff_t)w;

          if (nr < 0 || nc < 0 || (uintmax_t)nr >= game->args.rows ||
              (uintmax_t)nc >= game->args.cols)
            break;
          if (TTT_GAME_GET(game, (uintmax_t)nr, (uintmax_t)nc) != player)
            break;
          count++;
        }

        if (count >= game->args.win) {
          game->winner = player;
          game->end = true;
          return;
        }
      }
    }
  }

  for (uintmax_t r = 0; r < game->args.rows; r++) {
    for (uintmax_t c = 0; c < game->args.cols; c++) {
      if (!TTT_GAME_GET(game, r, c))
        return;
    }
  }

  game->end = 1;
}

void ttt_game_loop(ttt_game * game) {
  for (uintmax_t p = 0; p < game->args.players; p++) {
    game->row = game->col = 0;
    ttt_game_print(game);
    ttt_game_check(game);

    if (game->end) {
      game->winner ? printf("player %" PRIuMAX " won the game!\n", game->winner)
                   : puts("it's a tie, folks!");
      exit(EXIT_SUCCESS);
    }

    printf("player %" PRIuMAX "'s turn\n", p + 1);

  ask_inputs:
    TTT_PUTSTR("your move's row... ");
    if (scanf("%" SCNuMAX "", &game->row) != 1)
      goto bad_input;
    if (game->row > game->args.rows)
      goto out_of_bounds;
    putchar('\n');

    TTT_PUTSTR("your move's col... ");
    if (scanf("%" SCNuMAX "", &game->col) != 1)
      goto bad_input;
    if (game->col > game->args.cols)
      goto out_of_bounds;
    putchar('\n');

    if (TTT_GAME_GET(game, game->row - 1, game->col - 1)) {
      puts("the position you entered is already full");
      goto ask_inputs;
    }

    TTT_GAME_SET(game, game->row - 1, game->col - 1, p + 1);
  }

  return;

bad_input:
  TTT_ERROR("failed to read input");

out_of_bounds:
  TTT_ERROR("the value you entered was too high");
}
