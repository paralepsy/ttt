#ifndef TTT_UTIL_H
#define TTT_UTIL_H

#include <stdio.h>  // IWYU pragma: export
#include <stdlib.h> // IWYU pragma: export

#define TTT_PUTSTR(MSG) fputs(MSG, stdout)

#define TTT_ERROR(MSG)                                                                             \
  fputs(MSG "\n", stderr);                                                                         \
  exit(EXIT_FAILURE)

#define TTT_ERRORF(MSG, ...)                                                                       \
  fprintf(stderr, MSG "\n", __VA_ARGS__);                                                          \
  exit(EXIT_FAILURE)

#endif
