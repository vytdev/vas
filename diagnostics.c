/*
 * diagnostics.c -- Diagnostics tools.
 *
 * Copyright (C) 2026 Vincent Yanzee J. Tan
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>

#include "diagnostics.h"
#include "lexer.h"


void diag_printtok(token_t const *T, const char *fmt, ...)
{
  char *line = tok_linestart(T);
  char *end = T->L->src + T->L->len;
  size_t i;

  /* print message */
  va_list args;
  printf("%s:%zu:%zu: ", tok_getid(T), T->line, T->vcol);
  va_start(args, fmt);
  vprintf(fmt, args);
  va_end(args);

  /* print line */
  printf("%5zu | ", T->line);
  while (line < end && !viscrlf(*line))
    fputc(*line++, stdout);
  fputc('\n', stdout);

  /* print marking */
  printf("      | ");
  for (i = 1; i < T->vcol; i++)
    fputc(' ', stdout);
  for (i = 0; i < T->len; i++)
    fputc('^', stdout);
  fputc('\n', stdout);

}
