#ifndef TTT_UTIL_H
#define TTT_UTIL_H

#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "args.h"

#define TTT_BOLD(ARGS) ARGS.color ? "\x1b[1m" : ""
#define TTT_ITALIC(ARGS) ARGS.color ? "\x1b[3m" : ""
#define TTT_RESET(ARGS) ARGS.color ? "\x1b[0m" : ""

static inline void ttt_putstr(const char * msg) { fputs(msg, stdout); }

__attribute__((noreturn)) static inline void ttt_error(const char * msg,
                                                       ttt_args args) {
  fprintf(stderr, "%serror: %s%s\n", TTT_BOLD(args), TTT_RESET(args), msg);
  exit(EXIT_FAILURE);
}

__attribute__((noreturn)) static inline void ttt_errorf(const char * msg,
                                                        ttt_args args, ...) {
  va_list vargs;
  va_start(vargs, args);
  fprintf(stderr, "%serror: %s", TTT_BOLD(args), TTT_RESET(args));
  vfprintf(stderr, msg, vargs);
  fputc('\n', stderr);
  va_end(vargs);
  exit(EXIT_FAILURE);
}

typedef struct ttt_color {
  uint8_t r, g, b;
} ttt_color;

// this is a whole bunch of math i don't understand
static inline ttt_color ttt_color_random(void) {
  double h = (double)rand() / (double)RAND_MAX;

  double s = 0.85;
  double l = 0.55;

  double q = l < 0.5 ? l * (1.0 + s) : l + s - l * s;
  double p = 2.0 * l - q;
  double rgb_t[3] = {h + 1.0 / 3.0, h, h - 1.0 / 3.0};
  double rgb_f[3];

  for (int i = 0; i < 3; i++) {
    double t = rgb_t[i];
    if (t < 0.0)
      t += 1.0;
    if (t > 1.0)
      t -= 1.0;

    if (t < 1.0 / 6.0)
      rgb_f[i] = p + (q - p) * 6.0 * t;
    else if (t < 1.0 / 2.0)
      rgb_f[i] = q;
    else if (t < 2.0 / 3.0)
      rgb_f[i] = p + (q - p) * (2.0 / 3.0 - t) * 6.0;
    else
      rgb_f[i] = p;
  }

  return (ttt_color){.r = (uint8_t)(rgb_f[0] * 255.0 + 0.5),
                     .g = (uint8_t)(rgb_f[1] * 255.0 + 0.5),
                     .b = (uint8_t)(rgb_f[2] * 255.0 + 0.5)};
}

#endif
