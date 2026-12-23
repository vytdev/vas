#include <stdlib.h>
#include "../vas.h"

DEF_ASM(mask) {
  lex_next(L, T);
  expect(T, T_NUMBER);

  uint64_t val;

  val = parse_num(T);
  if (val > 3) {
    printf("vas: mask: pos must be within 0-3\n\n");
    print_token(T);
    exit(1);
  }

  int pos = val & 3;


  lex_next(L, T);
  expect(T, T_COMMA);


  int mode = 0;

  lex_next(L, T);
  switch (T->type) {
    case T_DASH:  mode = 0; break;  /* clear */
    case T_PLUS:  mode = 1; break;  /* set */
    case T_TILDE: mode = 2; break;  /* toggle */
    default:
      printf("vas: mask: expected either '-', '+', or '~'\n\n");
      print_token(T);
      exit(1);
  }


  lex_next(L, T);
  expect(T, T_NUMBER);

  val = parse_num(T);

  /* check bounds */
  if (val > ((1<<16)-1)) {
    printf("vas: warning: value too big; only including the first 16\n"
           "     bits: %#"PRIx64"\n\n", val & 0xFFFF);
    print_token(T);
  }

  return w_opext(0x00) | (val & 0xFFFF) | (mode << 16) | (pos << 18);
}
