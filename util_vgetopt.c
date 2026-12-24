/*
 * util_getopt.c -- Implementation of vgetopt.
 *
 * Copyright (C) 2026 Vincent Yanzee J. Tan
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#include "util.h"


int    v_argc = 0;
char **v_argv = NULL;
char  *v_arg  = NULL;

/* whether opt is a vopt_t sentinel; i.e., {0,0,0,0} */
#define is_vopt_sentinel(opt) (!(opt)->c_short && !(opt)->c_long)

static char **argv = NULL;    /* current argv */
static int argc = 0;          /* current argc */

static char *active_short = NULL;
static int idx = 0;


static int do_long(char *curr, vopt_t *opts)
{
  size_t len;
  char *end;
  char *name;
  int arg_req;
  curr += 2;

  /* compute name length */
  end = strchr(curr, '=');
  if (end)  len = (size_t)(end - curr);
  else      len = strlen(curr);

  iter_opts:     /* loop for each entry in 'opts' */

  if (is_vopt_sentinel(opts)) {
    msg("unrecognized option '--%.*s'\n", (int)len, curr);
    return VOPT_INVAL;
  }

  name = opts->c_long;
  arg_req = opts->arg_req;

  if (!name || strlen(name) != len || strncmp(curr, name, len) != 0) {
    opts++;
    goto iter_opts;
  }

  /* = found, but the option expects no arg */
  if (end && arg_req == VOPT_NOARG) {
    msg("option '--%s' doesn't allow an argument\n", name);
    return VOPT_INVAL;
  }

  /* no =, but required arg; consume the next token */
  if (!end && arg_req == VOPT_REQARG) {
    if (idx >= argc) {
      msg("option '--%s' requires an argument\n", name);
      return VOPT_INVAL;
    }
    v_arg = argv[idx++];
  }

  /* has equal, and only either a VOPT_REQARG or VOPT_OPTARG */
  if (end)
    v_arg = end + 1;

  return opts->id;
}



static int do_short(vopt_t *opts)
{
  char ch = *active_short++;
  int arg_req;

  iter_opts:    /* loop through each entry of 'opts' */

  if (is_vopt_sentinel(opts)) {
    msg("invalid option -- '%c'\n", ch);
    return VOPT_INVAL;
  }

  if (!opts->c_short || opts->c_short != ch) {
    opts++;
    goto iter_opts;
  }

  arg_req = opts->arg_req;

  /* no arg needed; return then process left shorts on the
     next call */
  if (arg_req == VOPT_NOARG)
    return opts->id;

  /* arg is either required or optional, and there are still
     chars left; treat those as this option's arg */
  if (*active_short) {
    v_arg = active_short;
    active_short = NULL;
    return opts->id;
  }

  /* just return if there's no arg for option */
  if (arg_req == VOPT_OPTARG)
    return opts->id;

  /* only VOPT_REQARG would need to consume the next token */
  if (idx >= argc) {
    msg("option requires an argument -- '%c'\n", ch);
    return VOPT_INVAL;
  }

  v_arg = argv[idx++];
  return opts->id;
}



int vgetopt(int new_argc, char **new_argv, vopt_t *opts)
{
  char *curr;

  /* resets vgetopt */
  if (!new_argv || !opts) {
    if (v_argv)
      free(v_argv);
    v_argc = 0;
    v_arg = NULL;

    argc = 0;
    argv = NULL;
    active_short = NULL;
    idx = 0;

    return VOPT_END;
  }

  /* we're parsing a new argv */
  if (argv != new_argv) {
    if (v_argv)
      free(v_argv);
    v_argv = (char**)malloc(sizeof(char*) * (unsigned int)new_argc);
    if (!v_argv)
      die("vgetopt: could not allocate memory\n");
    v_argc = 1;
    v_argv[0] = new_argv[0];

    argv0 = new_argv[0];    /* for convenience */

    argc = new_argc;
    argv = new_argv;
    active_short = NULL;
    idx = 1;
  }

  /* always set to NULL unless needed */
  v_arg = NULL;


  /* currently has active short options left unprocessed */
  if (active_short)
    goto resume_short;


  begin:

  if (idx >= argc)
    return VOPT_END;

  curr = argv[idx++];

  /* positional arg */
  if (curr[0] != '-' || curr[1] == '\0') {
    v_argv[v_argc++] = curr;
    goto begin;        /* consume all positionals */
  }

  /* now we've got two dashes */
  if (curr[1] == '-') {

    /* end-of-options; set the rest as positional args */
    if (curr[2] == '\0') {
      while (idx < argc)
        v_argv[v_argc++] = argv[idx++];
      return VOPT_END;
    }

    /* long option */
    return do_long(curr, opts);
  }

  /* short option */
  active_short = curr + 1;

  resume_short:

  if (*active_short)
    return do_short(opts);

  /* no more unprocessed short options left */
  active_short = NULL;
  goto begin;
}
