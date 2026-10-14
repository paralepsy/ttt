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

  puts("\t--width <number>");
  puts("\t\twidth of the board");

  puts("\t--height <number>");
  puts("\t\theight of the board");

  puts("\t--win <number>");
  puts("\t\tstreak needed to win");
}

ttt_args ttt_args_parse(const int argc, const char * const * argv) {
  ttt_args args = {3, 3, 3};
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
    } else if (!strcmp(current, "--width")) {
      if (i + 1 >= argc)
        goto bad_argc;
      args.width = (uint64_t)strtoull(next, &endptr, 0);
      if (*endptr != '\0')
        goto bad_endptr;
      i++;
    } else if (!strcmp(current, "--height")) {
      if (i + 1 >= argc)
        goto bad_argc;
      args.height = (uint64_t)strtoull(next, &endptr, 0);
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
    } else {
      TTT_ERRORF("argument #%d '%s' is unrecognized", i, current);
    }
  }

  if (!args.width || !args.height || !args.win) {
    TTT_ERROR("board dimensions or win streak cannot be 0");
  } else if (args.win > args.width && args.win > args.height) {
    TTT_ERROR("win streak is larger than the dimensions of the board");
  }

  return args;

bad_argc:
  TTT_ERRORF("argument #%d '%s' should be followed by a number", i, current);

bad_endptr:
  TTT_ERRORF("argument #%d '%s' should be followed by a number, got '%s'", i,
             current, next);
}
