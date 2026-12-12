/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetArrangementBarY ov018_021f44b0_usa_m2c_context_tables_sweep_sp2p4_array0_s
#define gArrangementLayoutY target_0220b5e0
#define IsArrangementHighlighting target_021f7928
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
#include "wwdiy/music_editor.h"

/* The y halfword of the 64-byte layout records (ArrangementLayout, table at
 * 0220b5dc): the symbol 0220b5e0 is record + 4. */
typedef struct ArrangementWidgetLayout {
    s16 y;
    unsigned char pad2[0x40 - 2];
} ArrangementWidgetLayout;

extern ArrangementWidgetLayout gArrangementLayoutY[];
extern s32 IsArrangementHighlighting();

/* Returns the layout y of the bar of `slot` (the name says x; the callers
 * compare it with touch y and store it in widget y). While highlighting
 * (mode 5) the bars sit 8 px lower in the first row and 16 px in the
 * second. */
s16 GetArrangementBarY(ArrangementScene *scene, s32 slot) {
    s16 y;
    s32 widget;

    if (IsArrangementHighlighting(scene) != 0) {
        widget = slot + ARRANGE_SLOT_WIDGETS;
        if (slot < ARRANGE_SLOTS_PER_ROW) {
            y = gArrangementLayoutY[widget].y + 8;
        } else {
            y = gArrangementLayoutY[widget].y + 16;
        }
        return y;
    }
    return gArrangementLayoutY[slot + ARRANGE_SLOT_WIDGETS].y;
}
