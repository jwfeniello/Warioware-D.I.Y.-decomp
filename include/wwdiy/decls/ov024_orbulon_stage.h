/* Routines and globals of ov024_orbulon_stage that several of its sources share.
 *
 * Declared here once for the sources that use them. Each name maps to its
 * link name through the source's NAMES block (data/link_names.tsv,
 * scripts/src_layout.py); the comment after a declaration is its address.
 * The types are plain C types: a source that sees one of these through a
 * type of its own (a struct view) keeps its own declaration. src/README.md
 * explains these headers.
 *
 * C and C++ compatible. */
#ifndef WWDIY_DECLS_OV024_ORBULON_STAGE_H
#define WWDIY_DECLS_OV024_ORBULON_STAGE_H
#include "wwdiy/types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Data, by address. */
extern unsigned char vtable_CGPOb_021f149c[]; /* 0x021f149c */
extern unsigned char vtable_CGPOb[]; /* 0x021f14fc */
extern unsigned char vtable_CGPOb_021f15fc[]; /* 0x021f15fc */

#ifdef __cplusplus
}
#endif

#endif
