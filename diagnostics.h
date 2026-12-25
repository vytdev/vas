/*
 * diagnostics.h -- Diagnostics tools.
 *
 * Copyright (C) 2026 Vincent Yanzee J. Tan
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#ifndef VAS_DIAGNOSTICS_
#define VAS_DIAGNOSTICS_ 1

#include "lexer.h"


/* Pretty-prints a token. */
void diag_printtok(token_t const *T, const char *fmt, ...);

#endif /* VAS_DIAGNOSTICS_ */
