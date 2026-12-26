/*
 * diagnostics.h -- Diagnostics tools.
 *
 * Copyright (C) 2026 Vincent Yanzee J. Tan
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#ifndef VAS_DIAGNOSTICS_
#define VAS_DIAGNOSTICS_ 1

#include <stdint.h>

#include "lexer.h"


extern int dw_nwarn;  /* number of emitted warnings */
extern int dw_nerr;   /* number of emitted errors */


/* diagnostic message ids */
typedef enum {
DW_UNKNOWN = -1,
#define D(n,str_n,fmt,helptext)  DW_##n,
#include "dw.h"
#undef D
dw_num
} dw_id;


/* Do not use directly; diagnostic flags. */
extern uint64_t dw_[(dw_num + 63) / 64];

/* Manage diagnostics flags. */
#define dw_set(idx)  (dw_[(idx) / 64] |=   (uint64_t)1 << ((idx) % 64))
#define dw_clr(idx)  (dw_[(idx) / 64] &= ~((uint64_t)1 << ((idx) % 64)))
#define dw_get(idx) ((dw_[(idx) / 64] >> ((idx) % 64)) & 1)

/* Emits a warning (recoverable error). */
void dwarn(token_t const *T, int id, ...);

/* Emits an error (non-recoverable error). */
void derror(token_t const *T, int id, ...);

/* Returns dw id from name, or -1 if unknown. */
int dw_getid(char *name);

/* Returns fmt from id, or NULL if unknown. */
const char *dw_getfmt(int id);

/* Print message with token info. */
void dw_message(token_t const *T, const char *tag, const char *fmt, ...);

/* Prints a line. */
void dw_printline(char *line, char *end);

/* Pretty-prints a token. */
void dw_printtok(token_t const *T);

/* Print diagnostics stats. */
void dw_printstats(void);

/* Reset diagnostics stats. */
void dw_reset(void);

#endif /* VAS_DIAGNOSTICS_ */
