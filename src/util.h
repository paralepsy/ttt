#ifndef TTT_UTIL_H
#define TTT_UTIL_H

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

static inline void ttt_putstr(const char * msg) { fputs(msg, stdout); }

static inline void ttt_error(const char * msg) {
  ttt_putstr(msg);
  fputc('\n', stderr);
  exit(EXIT_FAILURE);
}

static inline void ttt_errorf(const char * msg, ...) {
  va_list args;
  va_start(args, msg);
  vfprintf(stderr, msg, args);
  fputc('\n', stderr);
  va_end(args);
}

#endif
