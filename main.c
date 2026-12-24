#include <stddef.h>
#include <stdio.h>
#include <string.h>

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
    die("Could not open file: %s\n", inname);

  /* open the output file */
  outfile = fopen(outname ? outname : "a.out", "wb");
  if (!outfile || ferror(outfile))
    die("Could not open output file: %s\n", outname);

  /* TODO: actual stuff */
  src = read_ascii(infile, &len);
  fwrite(src, 1, len, stdout);
  fwrite(src, 1, len, outfile);

  return 0;
}


/* Show CLI help. */
static void show_help(void)
{
  printf("usage: %s [option...] [file | -]\n", argv0);
  printf(
  "If file is not given, or if -, read stdin.\n"
  "\n"
  "  -h, --help              show this help\n"
  "  -o, --output BINFILE    name of codegen output (default: a.out)\n"
  "\n"
  "Report bugs to <https://github.com/vytdev/vas>\n"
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
        show_help();
        return 0;
      case 'o':
        outname = v_arg;
        break;
      case VOPT_INVAL:
        msg("Use '--help' for more info.\n");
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
