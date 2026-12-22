/* Routines and globals of ov019_microgame_editor that several of its sources share.
 *
 * Declared here once for the sources that use them. Each name maps to its
 * link name through the source's NAMES block (data/link_names.tsv,
 * scripts/src_layout.py); the comment after a declaration is its address.
 * The types are plain C types: a source that sees one of these through a
 * type of its own (a struct view) keeps its own declaration. src/README.md
 * explains these headers.
 *
 * C and C++ compatible. */
#ifndef WWDIY_DECLS_OV019_MICROGAME_EDITOR_H
#define WWDIY_DECLS_OV019_MICROGAME_EDITOR_H
#include "wwdiy/types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Data, by address. */
/* The editor's three vtables: the scene, its resource base (0x5FEDC) and
 * its control (0x38). */
extern u8 gMicrogameEditorVtable[]; /* 0x0220c104 */
extern u8 vtable_CGTCEditor[]; /* 0x0220c164 */
extern u8 vtable_CGTCEditor_0220c1d4[]; /* 0x0220c1d4 */

/* Menu/GTC background files (see LoadEditorTabBackground). */
extern s32 str_GTCEB1_NCLR; /* 0x0220f31c */
extern s32 str_GTCEO1_NCLR; /* 0x0220f328 */
extern u8 gEditorSpaceText[]; /* 0x0220f360 */ /* the string " " */

/* Routines, by address. */
u32 ClampRuleValue(u32 value, u32 low, u32 high); /* 0x021e389c */

void ClampInt_021e93b8(int *value, int min, int max); /* 0x021e93b8 */

void UpdatePopupSideArrows(void *); /* 0x021fc800 */

#ifdef __cplusplus
}
#endif

#endif
