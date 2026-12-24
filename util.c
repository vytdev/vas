/*
 * util.c -- vas function utilities.
 *
 * Copyright (C) 2026 Vincent Yanzee J. Tan
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "util.h"


/* Set by vgetopt(). */
char *argv0 = "vas";


void die(const char *fmt, ...)
{
  va_list args;
  va_start(args, fmt);
  fprintf(stderr, "%s: ", argv0);
  vfprintf(stderr, fmt, args);
  fprintf(stderr, "%s: aborting...\n", argv0);
  va_end(args);
  exit(1);
}


void msg(const char *fmt, ...)
{
  va_list args;
  va_start(args, fmt);
  fprintf(stderr, "%s: ", argv0);
  vfprintf(stderr, fmt, args);
  va_end(args);
}


char *read_ascii(FILE *f, size_t *v_len)
{
  char buf[BUFSIZE];
  char *data = NULL;
  size_t pos = 0;
  size_t curr_alloc;
  size_t got;

  curr_alloc = BUFSIZE;
  data = malloc(curr_alloc);
  if (!data)
    die("read_ascii: could not allocate memory\n");

  while (!feof(f)) {
    got = fread(buf, 1, BUFSIZE, f);
    if (ferror(f))
      die("read_ascii: unknown error occured while reading the file\n");

    if (curr_alloc - pos < got) {
      data = realloc(data, curr_alloc *= 2);
      if (!data)
        die("read_ascii: could not reallocate memory to %z\n",
             curr_alloc);
    }

    memcpy(data + pos, buf, got);
    pos += got;
  }

  if (v_len)
    *v_len = pos;
  return data;
}
