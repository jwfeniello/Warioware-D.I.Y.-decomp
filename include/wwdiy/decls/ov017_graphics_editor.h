/* Routines and globals of ov017_graphics_editor that several of its sources share.
 *
 * Declared here once for the sources that use them. Each name maps to its
 * link name through the source's NAMES block (data/link_names.tsv,
 * scripts/src_layout.py); the comment after a declaration is its address.
 * The types are plain C types: a source that sees one of these through a
 * type of its own (a struct view) keeps its own declaration. src/README.md
 * explains these headers.
 *
 * C and C++ compatible. */
#ifndef WWDIY_DECLS_OV017_GRAPHICS_EDITOR_H
#define WWDIY_DECLS_OV017_GRAPHICS_EDITOR_H
#include "wwdiy/types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Data, by address. */
extern u8 vtable_CGTGEditor_02203358[]; /* 0x02203358 */ /* vtable at 0 */
extern u8 vtable_CGTGEditor[]; /* 0x022033b8 */ /* vtable of the scene's control at 0x38 */
extern u8 vtable_CGTGEditor_02203428[]; /* 0x02203428 */ /* vtable at 0x23E5C */

extern u8 vtable_CGTOEditor_022059f8[]; /* 0x022059f8 */ /* vtable at 0 */
extern u8 vtable_CGTOEditor[]; /* 0x02205a58 */ /* vtable of the scene's control at 0x38 */
extern u8 vtable_CGTOEditor_02205ac8[]; /* 0x02205ac8 */ /* vtable at 0x1B230 */
extern u8 str_GTOE1_NSCR[]; /* 0x02206dac */

/* Routines, by address. */
void ClampInt_021e4664(s32 *value, s32 low, s32 high); /* 0x021e4664 */

void WrapValueToRange(s32 *value, s32 low, s32 high); /* 0x021e98b0 */

void ClampShort_021faa54(short *value, short min, short max); /* 0x021faa54 */

#ifdef __cplusplus
}
#endif

#endif
