/*
 * lexer.c -- Source text tokenizer.
 *
 * Copyright (C) 2026 Vincent Yanzee J. Tan
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "lexer.h"


/* Peek char. */
#define peek(L) ((L)->src[(L)->pos])

/* Advance the lexer and set pos info for the next char. */
static void lex_increment(lexer_t *L);

/* Create the next token from where the lexer left off. */
static token_t lex_tokenize(lexer_t *L);



void lex_init(lexer_t *L, char *id, char *src, size_t len)
{
  L->state = 0;

  L->id = id;
  L->src = src;

  L->len = len;
  L->pos = 0;

  L->line = 1;
  L->col = 1;
  L->vcol = 1;
}


static void lex_increment(lexer_t *L)
{
  if (L->pos >= L->len)
    return;

  L->col++;     /* always increment; reset only if CR/LF */
  switch (peek(L)) {
    case '\n':
      L->line++;
      /* fallthrough */
    case '\r':
      L->col = 1;
      L->vcol = 1;
      break;
    case '\t':
      L->vcol += TABSTOP - ((L->vcol - 1) % TABSTOP);
      break;
    default:
      L->vcol++;
  }

  L->pos++;
}


token_t const *lex_peek(lexer_t *restrict L)
{
  if (!lex_get(L, LEX_HAS_NEXT)) {
    L->next = lex_tokenize(L);
    lex_set(L, LEX_HAS_NEXT);
  }
  return &L->next;
}


token_t lex_next(lexer_t *restrict L)
{
  if (lex_get(L, LEX_HAS_NEXT)) {
    lex_clr(L, LEX_HAS_NEXT);
    return L->next;
  }
  return lex_tokenize(L);
}


/* Returns whether there are still chars left. */
#define has_ch(L) ((L)->len > (L)->pos)

/* Evaluates the next statement *while* there are still chars
   left AND the condition returns true. The condition should not
   mutate L. */
#define chis(L, ...) while (has_ch((L)) && (__VA_ARGS__))

/* Advance the lexer L's pos info and token T's length. */
#define advance(L, T) (lex_increment((L)), ++(T)->len)



/* Do number token. */
static void do_number(lexer_t *restrict L, token_t *restrict T)
{
  char ch = peek(L);
  T->type = T_NUMBER;

  if (ch == '0') {
    advance(L, T);
    ch = peek(L);

    /* binary number */
    if (ch == 'b') {
      advance(L, T);
      chis (L, ch = peek(L), ch == '0' || ch == '1')
        advance(L, T);
      return;
    }

    /* hex number */
    if (ch == 'x' || ch == 'X') {
      advance(L, T);
      chis (L, ch = peek(L),
            visdigit(ch) ||
            ('a' <= ch && ch <= 'f') ||
            ('A' <= ch && ch <= 'F')
          )
        advance(L, T);
      return;
    }

    /* octal number */
    chis (L, ch = peek(L), '0' <= ch && ch <= '7')
      advance(L, T);
    return;
  }

  /* decimal/base10 number */
  chis (L, ch = peek(L), visdigit(ch))
    advance(L, T);
}



/* Identify and create token. */
static void identify_token(lexer_t *restrict L, token_t *restrict T)
{
  char ch;

  /* get current char to decide what to do next */
  ch = peek(L);

  /* single-char tokens */
  #define do_char(t) (advance(L, T), T->type = (t))
  switch (ch) {
    case '\n': do_char(T_LINE);      return;
    case '-':  do_char(T_DASH);      return;
    case '+':  do_char(T_PLUS);      return;
    case '~':  do_char(T_TILDE);     return;
    case ',':  do_char(T_COMMA);     return;
    default:   break;        /* try multi-char tokens */
  }
  #undef do_char

  /* name or identifier */
  if (visalpha(ch)) {
    chis (L, ch = peek(L), visalnum(ch) || ch == '_')
      advance(L, T);
    T->type = T_NAME;
    return;
  }

  /* number */
  if (visdigit(ch)) {
    do_number(L, T);
    return;
  }

  /* unknown token */
  chis (L, ch = peek(L), !viswhite(ch) && ch != ';')
    advance(L, T);
  lex_set(L, LEX_BAD_TOK);
}



static token_t lex_tokenize(lexer_t *restrict L)
{
  token_t T;
  char ch;

  /* skip spaces */
  chis (L, ch = peek(L), visspace(ch))
    lex_increment(L);

  /* skip comments. first peek already done by chis above */
  if (has_ch(L) && ch == ';')
    chis (L, peek(L) != '\n')
      lex_increment(L);

  /* Setup token. */
  T.L = L;
  T.type = T_INVAL;

  T.len = 0;
  T.pos = L->pos;

  T.line = L->line;
  T.col = L->col;
  T.vcol = L->vcol;

  /* end-of-source */
  if ((L)->len <= (L)->pos) {
    T.type = T_EOF;
    lex_set(L, LEX_IS_END);
    return T;
  }

  identify_token(L, &T);
  return T;
}
