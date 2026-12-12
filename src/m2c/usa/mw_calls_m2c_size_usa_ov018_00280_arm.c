/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSoundEditorPanelVisibilityWide_021f7428 ov018_021f7428_usa_m2c
#define SetSoundEditorPanelVisibilityNarrow_021f74d8 ov018_021f74d8_usa_m2c
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
#include "wwdiy/music_editor.h"

 SetControlVisibility();

/* Shows or hides the slot widgets of columns 2-9 of both rows of 12: the
 * widgets indexed by slot (2-9, 14-21) and the slot bars (widgets[25 + slot]),
 * probably to make room for a panel. */
void SetSoundEditorPanelVisibilityWide_021f7428(ArrangementScene *scene, s32 visible) {
    s32 bar2;
    s32 cell;
    s32 cell2;
    s32 bar;

    cell = 2;
    do {
        SetControlVisibility(&scene->widgets[cell], visible);
        cell += 1;
    } while (cell < 10);
    cell2 = ARRANGE_SLOTS_PER_ROW + 2;
    do {
        SetControlVisibility(&scene->widgets[cell2], visible);
        cell2 += 1;
    } while (cell2 < ARRANGE_SLOTS_PER_ROW + 10);
    bar = ARRANGE_SLOT_WIDGETS + 2;
    do {
        SetControlVisibility(&scene->widgets[bar], visible);
        bar += 1;
    } while (bar < ARRANGE_SLOT_WIDGETS + 10);
    bar2 = ARRANGE_SLOT_WIDGETS + ARRANGE_SLOTS_PER_ROW + 2;
    do {
        SetControlVisibility(&scene->widgets[bar2], visible);
        bar2 += 1;
    } while (bar2 < ARRANGE_SLOT_WIDGETS + ARRANGE_SLOTS_PER_ROW + 10);
}

/* The same for columns 3-8. */
void SetSoundEditorPanelVisibilityNarrow_021f74d8(ArrangementScene *scene, s32 visible) {
    s32 bar2;
    s32 cell;
    s32 cell2;
    s32 bar;

    cell = 3;
    do {
        SetControlVisibility(&scene->widgets[cell], visible);
        cell += 1;
    } while (cell < 9);
    cell2 = ARRANGE_SLOTS_PER_ROW + 3;
    do {
        SetControlVisibility(&scene->widgets[cell2], visible);
        cell2 += 1;
    } while (cell2 < ARRANGE_SLOTS_PER_ROW + 9);
    bar = ARRANGE_SLOT_WIDGETS + 3;
    do {
        SetControlVisibility(&scene->widgets[bar], visible);
        bar += 1;
    } while (bar < ARRANGE_SLOT_WIDGETS + 9);
    bar2 = ARRANGE_SLOT_WIDGETS + ARRANGE_SLOTS_PER_ROW + 3;
    do {
        SetControlVisibility(&scene->widgets[bar2], visible);
        bar2 += 1;
    } while (bar2 < ARRANGE_SLOT_WIDGETS + ARRANGE_SLOTS_PER_ROW + 9);
}
