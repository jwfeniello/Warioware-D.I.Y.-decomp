/* Routines and globals of ov012_game_maker that several of its sources share.
 *
 * Declared here once for the sources that use them. Each name maps to its
 * link name through the source's NAMES block (data/link_names.tsv,
 * scripts/src_layout.py); the comment after a declaration is its address.
 * The types are plain C types: a source that sees one of these through a
 * type of its own (a struct view) keeps its own declaration. src/README.md
 * explains these headers.
 *
 * C and C++ compatible. */
#ifndef WWDIY_DECLS_OV012_GAME_MAKER_H
#define WWDIY_DECLS_OV012_GAME_MAKER_H
#include "wwdiy/types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Data, by address. */
extern u8 vtable_CGTHome_021ed6e0[]; /* 0x021ed6e0 */
extern u8 vtable_CGTHome[]; /* 0x021ed740 */
extern u8 vtable_CGTHome_021ed7b0[]; /* 0x021ed7b0 */

/* Routines, by address. */
void SetUpMicrogameMaker(void *); /* 0x021e00d8 */

void LoadObjectPreviewFrames(void *); /* 0x021e7208 */
void DrawMakerObjectIcons(void *); /* 0x021e7318 */
void DrawCommandText(u8 *scene); /* 0x021e74ec */
void DrawMakerGameTitle(u8 *scene); /* 0x021e7594 */
void DrawCreationModeBackgrounds(void *); /* 0x021e787c */
void RefreshMakerPartButtons(void *); /* 0x021e7c8c */
void ShowArtCapacityDigits(void *scene, u32 value); /* 0x021e87d4 */
void UpdateSongOverviewMarks(void *); /* 0x021e914c */
void UpdateMakerImportObjectButton(void *); /* 0x021e9488 */

#ifdef __cplusplus
}
#endif

#endif
