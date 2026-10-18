#include "game.h"

#include <inttypes.h>
#include <stdint.h>
#include <stdlib.h>

#include "util.h"

static inline uintmax_t ttt_game_get(ttt_game * game, uintmax_t row,
                                     uintmax_t col) {
  return game->grid[row * game->args.cols + col];
}

static inline void ttt_game_set(ttt_game * game, uintmax_t row, uintmax_t col,
                                uintmax_t new) {
  game->grid[row * game->args.cols + col] = new;
}

void ttt_game_print(ttt_game * game) {
  static uintmax_t player = 0;
  static ttt_color color = {0};

  printf("\033[2J\033[H%*s", (int)(game->len), "");
  for (uintmax_t c = 0; c < game->args.cols; c++) {
    printf("%s %*" PRIuMAX "%s", TTT_ITALIC(game->args), (int)game->len, c + 1,
           TTT_RESET(game->args));
  }
  putchar('\n');

  for (uintmax_t c = 0; c < game->args.cols; c++) {
    if (!c)
      printf("%*s ┌", (int)(game->len), "");
    for (uintmax_t l = 0; l < game->len; l++)
      ttt_putstr("─");
    if (c < game->args.cols - 1)
      ttt_putstr("┬");
    else
      ttt_putstr("┐\n");
  }

  for (uintmax_t r = 0; r < game->args.rows; r++) {
    printf("%s%*" PRIuMAX "%s │", TTT_ITALIC(game->args), (int)(game->len),
           r + 1, TTT_RESET(game->args));

    for (uintmax_t c = 0; c < game->args.cols; c++) {
      player = ttt_game_get(game, r, c);
      if (!player)
        for (uintmax_t l = 0; l < game->len; l++)
          putchar(' ');
      else {
        if (game->args.color) {
          color = game->player_colors[player - 1];
          if (!game->args.symbol)
            printf("\x1b[38;2;%" PRIu8 ";%" PRIu8 ";%" PRIu8 "m%*" PRIuMAX
                   "%s ",
                   color.r, color.g, color.b, (int)(game->len - 1), player,
                   TTT_RESET(game->args));
          else
            printf("\x1b[38;2;%" PRIu8 ";%" PRIu8 ";%" PRIu8 "m%*s%s ", color.r,
                   color.g, color.b, (int)(game->len - 1), game->args.symbol,
                   TTT_RESET(game->args));
        } else
          printf("%*" PRIuMAX " ", (int)game->len - 1, player);
      }
      ttt_putstr("│");
    }

    putchar('\n');

    if (r < game->args.rows - 1) {
      for (uintmax_t c = 0; c < game->args.cols; c++) {
        if (!c)
          printf("%*s ├", (int)(game->len), "");
        for (uintmax_t l = 0; l < game->len; l++)
          ttt_putstr("─");
        if (c < game->args.cols - 1)
          ttt_putstr("┼");
        else
          ttt_putstr("┤\n");
      }
    } else {
      for (uintmax_t c = 0; c < game->args.cols; c++) {
        if (!c)
          printf("%*s └", (int)(game->len), "");
        for (uintmax_t l = 0; l < game->len; l++)
          ttt_putstr("─");
        if (c < game->args.cols - 1)
          ttt_putstr("┴");
        else
          ttt_putstr("┘\n");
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
      player = ttt_game_get(game, r, c);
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
          if (ttt_game_get(game, (uintmax_t)nr, (uintmax_t)nc) != player)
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
      if (!ttt_game_get(game, r, c))
        return;
    }
  }

  game->end = 1;
}

bool ttt_game_move(ttt_game * game, uintmax_t player) {
  while (game->args.down_gravity && game->row + 1 < game->args.rows &&
         !ttt_game_get(game, game->row + 1, game->col))
    game->row++;

  while (game->args.up_gravity && game->row > 0 &&
         !ttt_game_get(game, game->row - 1, game->col))
    game->row--;

  while (game->args.right_gravity && game->col + 1 < game->args.cols &&
         !ttt_game_get(game, game->row, game->col + 1))
    game->col++;

  while (game->args.left_gravity && game->col > 0 &&
         !ttt_game_get(game, game->row, game->col - 1))
    game->col--;

  if (ttt_game_get(game, game->row, game->col))
    return false;

  ttt_game_set(game, game->row, game->col, player);
  return true;
}

void ttt_game_loop(ttt_game * game) {
  static bool vertical, horizontal;
  static ttt_color color;
  vertical = game->args.up_gravity || game->args.down_gravity;
  horizontal = game->args.right_gravity || game->args.left_gravity;

  for (uintmax_t p = 0; p < game->args.players; p++) {
    game->row = game->col = 1;
    ttt_game_print(game);
    ttt_game_check(game);

    if (game->end) {
      game->winner
          ? printf("%splayer %" PRIuMAX " won the game!%s\n",
                   TTT_BOLD(game->args), game->winner, TTT_RESET(game->args))
          : printf("%sit's a tie, folks!%s\n", TTT_ITALIC(game->args),
                   TTT_RESET(game->args));
      exit(EXIT_SUCCESS);
    }

    if (game->args.color) {
      color = game->player_colors[p];
      if (!game->args.symbol)
        printf("player \x1b[38;2;%" PRIu8 ";%" PRIu8 ";%" PRIu8 "m%" PRIuMAX
               "%s's turn\n\n",
               color.r, color.g, color.b, p + 1, TTT_RESET(game->args));
      else
        printf("player \x1b[38;2;%" PRIu8 ";%" PRIu8 ";%" PRIu8
               "m%s%s's turn\n\n",
               color.r, color.g, color.b, game->args.symbol,
               TTT_RESET(game->args));
    } else
      printf("player %" PRIuMAX "'s turn\n\n", p + 1);

  ask_inputs:
    if (!vertical || horizontal) {
      ttt_putstr("your move's row... ");
      if (scanf("%" SCNuMAX "", &game->row) != 1)
        goto bad_input;
      if (!game->row || game->row > game->args.rows)
        goto out_of_bounds;
    }

    if (!horizontal || vertical) {
      ttt_putstr("your move's col... ");
      if (scanf("%" SCNuMAX "", &game->col) != 1)
        goto bad_input;
      if (!game->col || game->col > game->args.cols)
        goto out_of_bounds;
    }

    game->row--;
    game->col--;

    if (!ttt_game_move(game, p + 1)) {
      fprintf(stderr, "%serror: %sthe position you entered is already full\n\n",
              TTT_BOLD(game->args), TTT_RESET(game->args));
      goto ask_inputs;
    }
  }

  return;

bad_input:
  ttt_error("failed to read input", game->args);

out_of_bounds:
  fprintf(stderr,
          "%serror: %sthe value you entered was too high or too low\n\n",
          TTT_BOLD(game->args), TTT_RESET(game->args));
  goto ask_inputs;
}
