#include "args.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "util.h"

void ttt_args_version(void) { puts("ttt " TTT_VERSION); }

void ttt_args_help(const char * cmd) {
  ttt_args_version();
  puts("tic-tac-toe, on steroids!");

  printf("\n%s\n", cmd);

  puts("\t--help");
  puts("\t\tprint this message and exit");

  puts("\t--version");
  puts("\t\tprint the version and exit");

  puts("\t--cols <number>");
  puts("\t\tcols to be in the board");

  puts("\t--rows <number>");
  puts("\t\trows to be in the board");

  puts("\t--win <number>");
  puts("\t\tstreak needed to win");

  puts("\t--players <number>");
  puts("\t\tplayers participating");
}

ttt_args ttt_args_parse(const int argc, const char * const * argv) {
  ttt_args args = {3, 3, 3, 2};
  char * endptr = 0;
  const char * current = NULL;
  const char * next = NULL;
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
      args.cols = (uint64_t)strtoull(next, &endptr, 0);
      if (*endptr != '\0')
        goto bad_endptr;
      i++;
    } else if (!strcmp(current, "--rows")) {
      if (i + 1 >= argc)
        goto bad_argc;
      args.rows = (uint64_t)strtoull(next, &endptr, 0);
      if (*endptr != '\0')
        goto bad_endptr;
      i++;
    } else if (!strcmp(current, "--win")) {
      if (i + 1 >= argc)
        goto bad_argc;
      args.win = (uint64_t)strtoull(next, &endptr, 0);
      if (*endptr != '\0')
        goto bad_endptr;
      i++;
    } else if (!strcmp(current, "--players")) {
      if (i + 1 >= argc)
        goto bad_argc;
      args.players = (uint64_t)strtoull(next, &endptr, 0);
      if (*endptr != '\0')
        goto bad_endptr;
      i++;
    } else {
      TTT_ERRORF("argument #%d '%s' is unrecognized", i, current);
    }
  }

  if (!args.cols || !args.rows || !args.win || !args.players) {
    TTT_ERROR("board dimensions, win streak or player count cannot be 0");
  } else if (args.win > args.cols && args.win > args.rows) {
    TTT_ERROR("win streak is larger than the dimensions of the board");
  }

  return args;

bad_argc:
  TTT_ERRORF("argument #%d '%s' should be followed by a number", i, current);

bad_endptr:
  TTT_ERRORF("argument #%d '%s' should be followed by a number, got '%s'", i, current, next);
}
