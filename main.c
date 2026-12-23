#include <stdio.h>

#include "util.h"



static vopt_t opts[] = {
  { 'o', VOPT_OPTARG, 'o', "opt" },
  { 'r', VOPT_REQARG, 'r', "req" },
  { 'n', VOPT_NOARG,  'n', "non" },
  { 0,0,0,0 },
};


int main(int argc, char **argv)
{
  int opt;
  while ((opt = vgetopt(argc, argv, opts)) != VOPT_END)
    switch (opt) {
      case 'o': printf("opt=%s\n", v_arg); break;
      case 'r': printf("req=%s\n", v_arg); break;
      case 'n': printf("non=%s\n", v_arg); break;
      default: printf("got %d, '%c'\n", opt, (char)opt);
    }
  for (opt = 0; opt < v_argc; opt++)
    printf("v_argv[%d] = %s\n", opt, v_argv[opt]);
  return 1;
}
