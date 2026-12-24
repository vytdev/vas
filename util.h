/*
 * util.h -- vas function utilities.
 *
 * Copyright (C) 2026 Vincent Yanzee J. Tan
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#ifndef VAS_UTIL_
#define VAS_UTIL_ 1

#include <stdio.h>


/* Set by vgetopt(), or manually by main(). */
extern char *argv0;


/* buffer size for any intermediate values */
#define BUFSIZE 8192


/* Prints then exits from a fatal error. */
__attribute__((noreturn))
void die(const char *fmt, ...);

/* Prints a message with argv0 prefixed. */
void msg(const char *fmt, ...);

/* Reads an ASCII stream until eof. Returns one contiguous
   allocated buffer and updates *v_len.  */
char *read_ascii(FILE *f, size_t *v_len);


/* custom getopt option */
#define VOPT_NOARG   0    /* don't parse argument */
#define VOPT_REQARG  1    /* allows space */
#define VOPT_OPTARG  2    /* no space between short,
                            with equals on long */
typedef struct {
  int   id;
  int   arg_req;
  char  c_short;
  char *c_long;
} vopt_t;

extern int    v_argc;     /* Positional argc. */
extern char **v_argv;     /* Positional argv. */
extern char  *v_arg;      /* Argument to option. */

#define VOPT_END     (-1)  /* Done with no error. */
#define VOPT_INVAL   (-2)  /* Error occured and printed. */

/* Custom getopt. Returns ID, or any of the above. */
int vgetopt(int argc, char **argv, vopt_t *opts);

#endif /* VAS_UTIL_ */
