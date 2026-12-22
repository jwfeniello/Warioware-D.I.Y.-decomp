/* Routines and globals of ov008_makermatic that several of its sources share.
 *
 * Declared here once for the sources that use them. Each name maps to its
 * link name through the source's NAMES block (data/link_names.tsv,
 * scripts/src_layout.py); the comment after a declaration is its address.
 * The types are plain C types: a source that sees one of these through a
 * type of its own (a struct view) keeps its own declaration. src/README.md
 * explains these headers.
 *
 * C and C++ compatible. */
#ifndef WWDIY_DECLS_OV008_MAKERMATIC_H
#define WWDIY_DECLS_OV008_MAKERMATIC_H
#include "wwdiy/types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Data, by address. */
/* File names (Menu/Studio unless noted). */
extern char str_Menu_Studio[]; /* 0x021e63a4 */ /* "Menu/Studio" */
extern char str_StudioB0_NCLR[]; /* 0x021e63b0 */ /* "StudioB0.NCLR" */

#ifdef __cplusplus
}
#endif

#endif
