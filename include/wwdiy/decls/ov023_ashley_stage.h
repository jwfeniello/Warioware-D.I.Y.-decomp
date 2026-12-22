/* Routines and globals of ov023_ashley_stage that several of its sources share.
 *
 * Declared here once for the sources that use them. Each name maps to its
 * link name through the source's NAMES block (data/link_names.tsv,
 * scripts/src_layout.py); the comment after a declaration is its address.
 * The types are plain C types: a source that sees one of these through a
 * type of its own (a struct view) keeps its own declaration. src/README.md
 * explains these headers.
 *
 * C and C++ compatible. */
#ifndef WWDIY_DECLS_OV023_ASHLEY_STAGE_H
#define WWDIY_DECLS_OV023_ASHLEY_STAGE_H
#include "wwdiy/types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Data, by address. */
extern unsigned char vtable_CGPAs_021f00e8[]; /* 0x021f00e8 */
extern unsigned char vtable_CGPAs[]; /* 0x021f0148 */
extern unsigned char vtable_CGPAs_021f0248[]; /* 0x021f0248 */

#ifdef __cplusplus
}
#endif

#endif
