/*
 * diagnostics.c -- Diagnostics tools.
 *
 * Copyright (C) 2026 Vincent Yanzee J. Tan
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "diagnostics.h"
#include "lexer.h"


int dw_nwarn = 0;
int dw_nerror = 0;

uint64_t dw_[(dw_num + 63) / 64];


/* Prints a message with token info and a tag. */
static void message_v(token_t const *T, const char *tag,
                      const char *fmt, va_list args)
{
  printf("%s:%zu:%zu: %s: ",
      tok_getid(T), T->line, T->vcol, tag);
  vprintf(fmt, args);
}



void dw_emit(token_t const *T, int is_err, int id, ...)
{
  const char *fmt;
  va_list args;

  /* check if id is enabled first */
  if (!is_err && !dw_get(id))
    return;

  /* -Werror */
  if (dw_get(DW_ERROR))
    is_err = 1;
  fmt = dw_getfmt(id);

  va_start(args, id);
  message_v(T, is_err ? "error" : "warning", fmt, args);
  va_end(args);

  if (is_err)
    dw_nerror++;
  else
    dw_nwarn++;
}


void dw_printstats(void)
{
  if (dw_nwarn > 0)
    printf("Generated %u warnings.\n", dw_nwarn);
  if (dw_nerror > 0)
    printf("Found %u errors.\n", dw_nerror);
}


void dw_reset(void)
{
  dw_nwarn = 0;
  dw_nerror = 0;
}



int dw_getid(char *name)
{
  #define D(n,str_n,fmt,helptext) \
      if (strcmp((str_n), name) == 0) \
        return DW_##n;
  #include "dw.h"
  #undef D
  return DW_UNKNOWN;
}


const char *dw_getfmt(int id)
{
  switch (id) {
    #define D(n,str_n,fmt,helptext) case DW_##n: return (fmt);
    #include "dw.h"
    #undef D
    default: return NULL;
  }
}



void dw_printline(char *line, char *end)
{
  char ch;
  size_t vcol = 1, width;

  while (line < end && (ch = *line, !viscrlf(ch))) {
    line++;

    /* handle tab */
    if (ch == '\t') {
      width = TABSTOP - ((vcol - 1) % TABSTOP);
      vcol += width;
      while (width++ > 0)
        fputc(' ', stdout);
      continue;
    }

    fputc(ch, stdout);
  }

  fputc('\n', stdout);
}


void dw_printtok(token_t const *T)
{
  char *line = tok_linestart(T);
  char *end = T->L->src + T->L->len;
  size_t i;

  /* print line */
  printf("%5zu | ", T->line);
  dw_printline(line, end);

  /* TODO: secondary context ~~~~
           this is starting to feel over-engineered tho */

  /* print marking */
  printf("      | ");
  for (i = 1; i < T->vcol; i++)
    fputc(' ', stdout);
  for (i = 0; i < T->len; i++)
    fputc('^', stdout);
  printf("\n\n");         /* add one empty line for readability */
}


void dw_message(token_t const *T, const char *tag, const char *fmt, ...)
{
  va_list args;
  va_start(args, fmt);
  message_v(T, tag, fmt, args);
  va_end(args);
}
