#include "../vas.h"

DEF_ASM(trap) {
  lex_next(L, T);
  expect(T, T_NUMBER);

  uint64_t val = parse_num(T);

  /* check bounds */
  if (val > ((1<<16)-1)) {
    printf("vas: warning: value too big; only including the first 16\n"
           "     bits: %#"PRIx64"\n\n", val & 0xFFFF);
    print_token(T);
  }

  return w_op(0x00) | (val & 0xFFFF);
}
