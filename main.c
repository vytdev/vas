/*
 * vas -- An assembler for vyt.
 *
 * Copyright (C) 2026 Vincent Yanzee J. Tan
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include <stddef.h>
#include <stdio.h>
#include <string.h>

#include "diagnostics.h"
#include "lexer.h"
#include "util.h"


static int do_main_file(char *inname, char *outname)
{
  FILE *infile, *outfile;
  char *src;
  size_t len;

  /* open the input file */
  if (!inname || strcmp(inname, "-") == 0)
    infile = stdin;
  else
    infile = fopen(inname, "rb");
  if (!infile || ferror(infile))
    die("could not open file: %s\n", inname);

  /* open the output file */
  outfile = fopen(outname ? outname : "a.out", "wb");
  if (!outfile || ferror(outfile))
    die("could not open output file: %s\n", outname);

  src = read_ascii(infile, &len);

  /* print tokens */
  lexer_t L;
  token_t T;
  lex_init(&L, inname, src, len);
  while (!lex_isend(&L)) {
    T = lex_next(&L);
    diag_printtok(&T, "type: %d\n", T.type);
  }

  return 0;
}


/* Show CLI help. */
static void show_help(FILE *f)
{
  fprintf(f, "Usage: %s [OPTIONS] [FILE | -]\n", argv0);
  fprintf(f, "%s",
"If FILE is not given, or if -, read stdin."                                "\n"
                                                                            "\n"
"An assembler for vyt (WIP)"                                                "\n"
                                                                            "\n"
"Options:"                                                                  "\n"
"  -h, --help              show this help"                                  "\n"
"  -o, --output NAME       name of codegen output (default: a.out)"         "\n"
                                                                            "\n"
"Report bugs to <https://github.com/vytdev/vas/>"                           "\n"
"See also: <https://github.com/vytdev/vyt/>"                                "\n"
                                                                            "\n"
"Copyright (C) 2026 Vincent Yanzee J. Tan"                                  "\n"
"Licensed under GPLv3+ <https://gnu.org/licenses/gpl.html>."                "\n"
  );
}


static vopt_t opts[] = {
  { 'h', VOPT_NOARG,  'h', "help"   },
  { 'o', VOPT_REQARG, 'o', "output" },
  { 0,0,0,0 },
};


int main(int argc, char **argv)
{
  char *inname = NULL;
  char *outname = "a.out";

  int opt;
  while ((opt = vgetopt(argc, argv, opts)) != VOPT_END)
    switch (opt) {
      case 'h':
        show_help(stdout);
        return 0;
      case 'o':
        outname = v_arg;
        break;
      case VOPT_INVAL:
        msg("use '--help' for more info.\n");
        return 1;
      default: /* unlikely */
        die("wtf; tell vytdev abt this!!\n");
    }


  /* TODO: setup assembler stuff from options here */


  /* do positionals */
  if (v_argc > 2)
    msg("warning: other arguments will be ignored: %s ...\n",
        v_argv[2]);
  inname = v_argc > 1 ? v_argv[1] : "-";

  return do_main_file(inname, outname);
}
