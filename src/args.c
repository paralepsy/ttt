#include "args.h"

#include <inttypes.h>
#include <stdlib.h>
#include <string.h>

#include "util.h"

void ttt_args_version(void) { puts("ttt " TTT_VERSION); }

void ttt_args_help(const char * cmd) {
  ttt_args_version();
  puts("tic-tac-toe, on steroids!");
  puts("this program supports the NO_COLOR standard for disabling text "
       "formatting");

  printf("\n%s\n", cmd);

  puts("\t--help");
  puts("\t\tprint this message and exit");

  puts("\t--version");
  puts("\t\tprint the version and exit");

  puts("\t--cols <number>");
  puts("\t\tcols to be in the board (defaults to 3)");

  puts("\t--rows <number>");
  puts("\t\trows to be in the board (defaults to 3)");

  puts("\t--win <number>");
  puts("\t\tstreak needed to win (defaults to 3)");

  puts("\t--players <number>");
  puts("\t\tplayers participating (defaults to 2)");

  puts("\t--up-gravity");
  puts("\t\ttoggle the gravitation of pieces upwards");

  puts("\t--down-gravity");
  puts("\t\ttoggle the gravitation of pieces downwards");

  puts("\t--right-gravity");
  puts("\t\ttoggle the gravitation of pieces rightwards");

  puts("\t--left-gravity");
  puts("\t\ttoggle the gravitation of pieces leftwards");

  puts("\t--show-numbers");
  puts("\t\ttoggle whether to show numbers on moves; defaults to true if "
       "NO_COLOR is set");
}

ttt_args ttt_args_parse(const int argc, const char * const * argv) {
  ttt_args args = {.rows = 3,
                   .cols = 3,
                   .win = 3,
                   .players = 2,
                   .color = getenv("NO_COLOR") ? false : true};
  const char * current = NULL;
  const char * next = NULL;
  char * endptr = NULL;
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
      if (*endptr != '\0')
        goto bad_value;
      i++;
    } else if (!strcmp(current, "--rows")) {
      if (i + 1 >= argc)
        goto bad_argc;
      args.rows = strtoumax(next, &endptr, 0);
      if (*endptr != '\0')
        goto bad_value;
      i++;
    } else if (!strcmp(current, "--win")) {
      if (i + 1 >= argc)
        goto bad_argc;
      args.win = strtoumax(next, &endptr, 0);
      if (*endptr != '\0')
        goto bad_value;
      i++;
    } else if (!strcmp(current, "--players")) {
      if (i + 1 >= argc)
        goto bad_argc;
      args.players = strtoumax(next, &endptr, 0);
      if (*endptr != '\0')
        goto bad_value;
      i++;
    } else if (!strcmp(current, "--up-gravity"))
      args.up_gravity = !args.up_gravity;
    else if (!strcmp(current, "--down-gravity"))
      args.down_gravity = !args.down_gravity;
    else if (!strcmp(current, "--right-gravity"))
      args.right_gravity = !args.right_gravity;
    else if (!strcmp(current, "--left-gravity"))
      args.left_gravity = !args.left_gravity;
    else if (!strcmp(current, "--show-numbers"))
      args.show_numbers = !args.show_numbers;
    else
      ttt_errorf("argument #%d '%s%s%s' is unrecognized", args, i,
                 TTT_ITALIC(args), current, TTT_RESET(args));
  }

  if (!args.cols || !args.rows || !args.win || !args.players)
    ttt_error("board dimensions, win streak or player count cannot be 0", args);
  else if (args.win > args.cols && args.win > args.rows)
    ttt_error("win streak is larger than the dimensions of the board", args);

  if (!args.show_numbers && !args.color)
    args.show_numbers = true;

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
