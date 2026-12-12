/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetArrangementBarX ov018_021f44b0_usa_m2c_context_tables_sweep_sp2p4_array0_s
#define IsArrangementMode5 target_021f7928
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
#include "wwdiy/music_editor.h"

/* The 64-byte entries of the table at 0220b5e0, one per widget of
 * ArrangementScene.widgets; only x is read here. */
typedef struct ArrangementWidgetLayout {
    s16 x;
    unsigned char pad2[0x40 - 2];
} ArrangementWidgetLayout;

extern ArrangementWidgetLayout target_0220b5e0[];
extern s32 IsArrangementMode5();

/* Returns the layout x of the bar of `slot`. While highlighting (mode 5)
 * the bars sit 8 px further right in the first row and 16 px in the
 * second. */
s16 GetArrangementBarX(ArrangementScene *scene, s32 slot) {
    s16 x;
    s32 widget;

    if (IsArrangementMode5(scene) != 0) {
        widget = slot + ARRANGE_SLOT_WIDGETS;
        if (slot < ARRANGE_SLOTS_PER_ROW) {
            x = target_0220b5e0[widget].x + 8;
        } else {
            x = target_0220b5e0[widget].x + 16;
        }
        return x;
    }
    return target_0220b5e0[slot + ARRANGE_SLOT_WIDGETS].x;
}
