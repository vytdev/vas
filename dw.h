/*
 * dw.h -- Diagnostic message defs.
 *
 * Copyright (C) 2026 Vincent Yanzee J. Tan
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

/* Do not include this file directly; only used for auto-generating
   code or infos. */

#ifndef D
#define D(name,str_name,fmt,helptext)
#endif

/*  DW_<ID>     "cli-string"    "Message Format %d\n"  */


/* DW_ERROR is required */
D(ERROR,        "error",        "Include all errors\n",
    "turns all warnings into errors")
