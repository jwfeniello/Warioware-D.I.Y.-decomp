/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimateTilemapRevealStep ov018_021e94b0_usa_m2c_consensus_sweep_sp2p4_aggregate_s
#define gNoCallback target_020bfc00
#define gBgLayers target_021a0ad0
#define CopyTilemapRectangle target_0200906c
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef s32 M2C_UNK;
#include "wwdiy/music_editor.h"

extern MusicCallback gNoCallback; /* empty callback */
extern M2C_UNK gBgLayers;
void CopyTilemapRectangle(void *, s32, s32, u32, u32, void *, s32, s32);
void SetControlVisibility(void *, s32);

/* One step of a reveal animation driven by `widget`: copies a 3x1 tile
 * rectangle from images[11] to column (time >> 12) + 1, row 19. At column
 * 24 it shows the widget list at 0x1A3BC and clears the widget's
 * callback5C, which probably ends the animation. */
void AnimateTilemapRevealStep(NoteEditor *editor, MusicWidget *widget) {
    u32 column;

    column = (widget->time >> 12) + 1;
    CopyTilemapRectangle(&gBgLayers, 3, 1, column, 19U, &editor->images[11], 3, 1);
    if (column == 24) {
        SetControlVisibility(&editor->list1A3BC, 1);
        widget->callback5C = gNoCallback;
    }
}
