/* Routines and globals of ov000_title that several of its sources share.
 *
 * Declared here once for the sources that use them. Each name maps to its
 * link name through the source's NAMES block (data/link_names.tsv,
 * scripts/src_layout.py); the comment after a declaration is its address.
 * The types are plain C types: a source that sees one of these through a
 * type of its own (a struct view) keeps its own declaration. src/README.md
 * explains these headers.
 *
 * C and C++ compatible. */
#ifndef WWDIY_DECLS_OV000_TITLE_H
#define WWDIY_DECLS_OV000_TITLE_H
#include "wwdiy/types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Data, by address. */
extern s32 vtable_CTitle; /* 0x021e3260 */
extern s32 vtable_CTitle_021e32d0; /* 0x021e32d0 */

/* Routines, by address. */
void FreeTitleSceneResources(void *); /* 0x021e0f54 */
void SetTitleBrightnessDark(void *title, s32 layers, s32 level); /* 0x021e1208 */
void LoadTitlePalette(void *title, s32 target, s32 index); /* 0x021e1d7c */

#ifdef __cplusplus
}
#endif

#endif
