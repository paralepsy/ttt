#ifndef TTT_UTIL_H
#define TTT_UTIL_H

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

#define BOLD "\033[1m"
#define ITALIC "\033[3m"
#define RESET "\033[0m"

static inline void ttt_putstr(const char * msg) { fputs(msg, stdout); }

__attribute__((noreturn)) static inline void ttt_error(const char * msg) {
  fputs(BOLD "error: " RESET, stderr);
  fputs(msg, stderr);
  fputc('\n', stderr);
  exit(EXIT_FAILURE);
}

__attribute__((noreturn)) static inline void ttt_errorf(const char * msg, ...) {
  va_list args;
  va_start(args, msg);
  fputs(BOLD "error: " RESET, stderr);
  vfprintf(stderr, msg, args);
  fputc('\n', stderr);
  va_end(args);
  exit(EXIT_FAILURE);
}

#endif
