/* Routines and globals of ov014_comic_maker that several of its sources share.
 *
 * Declared here once for the sources that use them. Each name maps to its
 * link name through the source's NAMES block (data/link_names.tsv,
 * scripts/src_layout.py); the comment after a declaration is its address.
 * The types are plain C types: a source that sees one of these through a
 * type of its own (a struct view) keeps its own declaration. src/README.md
 * explains these headers.
 *
 * C and C++ compatible. */
#ifndef WWDIY_DECLS_OV014_COMIC_MAKER_H
#define WWDIY_DECLS_OV014_COMIC_MAKER_H
#include "wwdiy/types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Data, by address. */
/* The vtables: the table passed to the scene base, the scene's, its virtual
 * base's and its control's. */
extern s32 gComicHomeBaseVtables; /* 0x021e2dc4 */
/* The vtables: of the scene, of its virtual base, of its control, and the
 * table passed to the scene base. */
extern s32 gComicHomeVtable; /* 0x021e3170 */
extern s32 gComicHomeControlVtable; /* 0x021e31d0 */
extern s32 gComicHomeVirtualBaseVtable; /* 0x021e3240 */

/* Routines, by address. */
s32 StartComicPanel(void *, s32); /* 0x021e2378 */

#ifdef __cplusplus
}
#endif

#endif
