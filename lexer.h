/*
 * lexer.h -- Source text tokenizer.
 *
 * Copyright (C) 2026 Vincent Yanzee J. Tan
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#ifndef VAS_LEXER_
#define VAS_LEXER_ 1

#include <stddef.h>


#define TABSTOP 8


/* Token types */
typedef enum {
  T_INVAL,
  T_EOF,

  T_LINE,
  T_DASH,
  T_PLUS,
  T_TILDE,
  T_COMMA,

  T_NAME,
  T_NUMBER
} ttype_t;


typedef struct token token_t;
typedef struct lexer lexer_t;


/* Token info */
struct token {
  lexer_t *L;         /* lexer that created this token */
  ttype_t type;       /* type of token */

  size_t  len;        /* length of token */
  size_t  pos;        /* position of token fron L->src */

  size_t  line;       /* line number */
  size_t  col;        /* char column number */
  size_t  vcol;       /* virtual column number */
};

/* Lexer context */
struct lexer {
  int     state;      /* lexer state flags */

  char   *id;         /* identifier for the source */
  char   *src;        /* the source text */

  size_t  len;        /* length of src */
  size_t  pos;        /* position at src */

  size_t  line;       /* current line number */
  size_t  col;        /* current char column number */
  size_t  vcol;       /* current virtual column number */

  token_t next;       /* next token */
};


#define LEX_HAS_NEXT  0x0001  /* next token is available for consumption */
#define LEX_IS_END    0x0002  /* the lexer has reached the end of source */
#define LEX_BAD_TOK   0x0004  /* lexer encountered a bad token */

/* Lexer state. */
#define lex_get(L,val) ((L)->state & (val))     /* get state */
#define lex_set(L,val) ((L)->state |= (val))    /* set state */
#define lex_clr(L,val) ((L)->state &= ~(val))   /* clear state */


/* Returns whether the lexer has no more chars left. */
#define lex_isend(L)  (lex_get((L), LEX_IS_END))



/* Initialize lexer. */
void lex_init(lexer_t *L, char *id, char *src, size_t len);

/* Peek next token. */
token_t const *lex_peek(lexer_t *restrict L);

/* Consume next token. */
token_t lex_next(lexer_t *restrict L);

/* Get token start. */
#define tok_start(T) ((T)->L->src + (T)->pos)

/* Get start of line. */
#define tok_linestart(T) (tok_start((T)) - (T)->col + 1)

/* Determine whether token T is of type t. */
#define tok_istypeq(T,t) ((T)->type == (t))

/* Get token's corresponding source id. */
#define tok_getid(T) ((T)->L->id)


/* imma define what are these; without locale stuff */
#define viswhite(c) ((c) == ' '  || (c) == '\t' || (c) == '\n' || \
                     (c) == '\r' || (c) == '\v' || (c) == '\f')
#define viscrlf(c)  ((c) == '\r' || (c) == '\n')
#define visspace(c) ((c) == ' ' || (c) == '\t')
#define visdigit(c) ('0' <= (c) && (c) <= '9')
#define visuplet(c) ('A' <= (c) && (c) <= 'Z')
#define vislolet(c) ('a' <= (c) && (c) <= 'z')
#define visalpha(c) (visuplet((c)) || vislolet((c)))
#define visalnum(c) (visalpha((c)) || visdigit((c)))


#endif /* VAS_LEXER_ */
