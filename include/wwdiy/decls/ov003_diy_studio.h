/* Routines and globals of ov003_diy_studio that several of its sources share.
 *
 * Declared here once for the sources that use them. Each name maps to its
 * link name through the source's NAMES block (data/link_names.tsv,
 * scripts/src_layout.py); the comment after a declaration is its address.
 * The types are plain C types: a source that sees one of these through a
 * type of its own (a struct view) keeps its own declaration. src/README.md
 * explains these headers.
 *
 * C and C++ compatible. */
#ifndef WWDIY_DECLS_OV003_DIY_STUDIO_H
#define WWDIY_DECLS_OV003_DIY_STUDIO_H
#include "wwdiy/types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Data, by address. */
extern int vtable_CHouse; /* 0x021dfc1c */
extern int vtable_CHouse_021dfc8c; /* 0x021dfc8c */

#ifdef __cplusplus
}
#endif

#endif
