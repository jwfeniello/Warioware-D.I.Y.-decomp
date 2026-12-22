/* Routines and globals of ov018_music_editor that several of its sources share.
 *
 * Declared here once for the sources that use them. Each name maps to its
 * link name through the source's NAMES block (data/link_names.tsv,
 * scripts/src_layout.py); the comment after a declaration is its address.
 * The types are plain C types: a source that sees one of these through a
 * type of its own (a struct view) keeps its own declaration. src/README.md
 * explains these headers.
 *
 * C and C++ compatible. */
#ifndef WWDIY_DECLS_OV018_MUSIC_EDITOR_H
#define WWDIY_DECLS_OV018_MUSIC_EDITOR_H
#include "wwdiy/types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Data, by address. */
extern const u8 gKeyboardKeyShapes[]; /* 0x021fb13c */ /* enum KeyShape per note slot */

extern u8 gNoteEditorVtable[]; /* 0x02207f6c */ /* vtable at 0 */
extern u8 vtable_CGTSEditor[]; /* 0x02207fcc */ /* vtable at 0x38 */
extern u8 vtable_CGTSEditor_0220803c[]; /* 0x0220803c */ /* vtable at 0x30548 */

extern u8 vtable_CRTEditor_0220aa30[]; /* 0x0220aa30 */
extern u8 vtable_CRTEditor[]; /* 0x0220aa90 */
extern u8 vtable_CRTEditor_0220ab00[]; /* 0x0220ab00 */
extern short gArrangementLayoutX[]; /* 0x0220b5de */ /* layout x, see ArrangementLayout */

/* Routines, by address. */
void ClampInt_021de4e0(s32 *value, s32 min, s32 max); /* 0x021de4e0 */
void CopySoundTrackIcon(void *self, void *p); /* 0x021dee6c */
void UploadDrumPreviewTiles(void *self); /* 0x021def24 */
void DrawInstrumentGroupIcons(void *); /* 0x021dfe80 */

void SetSoundEditorPanelFlags_021e6f48(void *editor, s32 on); /* 0x021e6f48 */

void ConfigureScoreWindow(void *); /* 0x021ea214 */
void RefreshPatternOverview(void *); /* 0x021eac94 */
void UpdateTrackSelectorSprite(void *self); /* 0x021eadfc */

s32 IsSoundOptionFlag3Clear(...); /* 0x021f7a04 */

#ifdef __cplusplus
}
#endif

#endif
