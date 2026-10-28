#include "args.h"

#include <inttypes.h>
#include <stdlib.h>
#include <string.h>

#include "util.h"

void ttt_args_version(void) { puts("ttt " TTT_VERSION); }

void ttt_args_help(const char * cmd) {
  ttt_args_version();
  puts("tic-tac-toe, on steroids!");

  printf("\n%s\n", cmd);

  puts("  --help");
  puts("      print this message and exit");

  puts("  --version");
  puts("      print the version and exit");

  puts("  --cols <number>");
  puts("      cols to be in the board; defaults to 3");

  puts("  --rows <number>");
  puts("      rows to be in the board; defaults to 3");

  puts("  --win <number>");
  puts("      streak needed to win; defaults to 3");

  puts("  --players <number>");
  puts("      players participating; defaults to 2");

  puts("  --up-gravity");
  puts("      whether to gravitate pieces upwards");

  puts("  --down-gravity");
  puts("      whether to gravitate pieces downwards");

  puts("  --right-gravity");
  puts("      whether to gravitate pieces rightwards");

  puts("  --left-gravity");
  puts("      whether to gravitate pieces leftwards");

  puts("  --symbol <char>");
  puts("      which symbol to print at moves; may be overriden by --numbers");

  puts("  --numbers");
  puts("      whether to print numbers at moves; may be overriden by --symbol");
}

ttt_args ttt_args_parse(int argc, char ** argv) {
  ttt_args args = {.rows = 3,
                   .cols = 3,
                   .win = 3,
                   .players = 2,
                   .color = getenv("NO_COLOR") ? false : true};
  char * current = NULL, * next = NULL, * endptr = NULL;
  int i = 1;

  for (; i < argc; i++) {
    current = argv[i];
    next = argv[i + 1];

    if (!strcmp(current, "--help")) {
      ttt_args_help(argv[0]);
      exit(EXIT_SUCCESS);
    } else if (!strcmp(current, "--version")) {
      ttt_args_version();
      exit(EXIT_SUCCESS);
    } else if (!strcmp(current, "--cols")) {
      if (i + 1 >= argc)
        goto bad_argc;
      args.cols = strtoumax(next, &endptr, 0);
      if (*endptr != '\0' || endptr == next)
        goto bad_value;
      i++;
    } else if (!strcmp(current, "--rows")) {
      if (i + 1 >= argc)
        goto bad_argc;
      args.rows = strtoumax(next, &endptr, 0);
      if (*endptr != '\0' || endptr == next)
        goto bad_value;
      i++;
    } else if (!strcmp(current, "--win")) {
      if (i + 1 >= argc)
        goto bad_argc;
      args.win = strtoumax(next, &endptr, 0);
      if (*endptr != '\0' || endptr == next)
        goto bad_value;
      i++;
    } else if (!strcmp(current, "--players")) {
      if (i + 1 >= argc)
        goto bad_argc;
      args.players = strtoumax(next, &endptr, 0);
      if (*endptr != '\0' || endptr == next)
        goto bad_value;
      i++;
    } else if (!strcmp(current, "--symbol")) {
      if (i + 1 >= argc)
        goto bad_argc;
      args.symbol = *next;
      i++;
    } else if (!strcmp(current, "--numbers"))
      args.symbol = 0;
    else if (!strcmp(current, "--up-gravity"))
      args.up_gravity = !args.up_gravity;
    else if (!strcmp(current, "--down-gravity"))
      args.down_gravity = !args.down_gravity;
    else if (!strcmp(current, "--right-gravity"))
      args.right_gravity = !args.right_gravity;
    else if (!strcmp(current, "--left-gravity"))
      args.left_gravity = !args.left_gravity;
    else
      ttt_errorf("argument #%d '%s%s%s' is unrecognized", args, i,
                 TTT_ITALIC(args), current, TTT_RESET(args));
  }

  if (!args.cols || !args.rows || !args.win || !args.players)
    ttt_error("board dimensions, win streak or player count cannot be 0", args);
  else if (args.win > args.cols && args.win > args.rows)
    ttt_error("win streak is larger than the dimensions of the board", args);

  if (args.symbol && !args.color)
    args.symbol = 0;

  return args;

bad_argc:
  ttt_errorf("argument #%d '%s%s%s' should be followed by a number", args, i,
             TTT_ITALIC(args), current, TTT_RESET(args));

bad_value:
  ttt_errorf("argument #%d '%s%s%s' should be followed by a nonzero number, "
             "got '%s%s%s'",
             args, i, TTT_ITALIC(args), current, TTT_RESET(args),
             TTT_ITALIC(args), next, TTT_RESET(args));
}
