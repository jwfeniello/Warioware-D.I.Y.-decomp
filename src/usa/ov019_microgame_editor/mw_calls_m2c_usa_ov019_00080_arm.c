/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetEditorScrollFromControlOffset ov019_021e9f94_usa_m2c
#define SetEditorScrollToControlWithRowOffset ov019_021eb220_usa_m2c
#define ClampInt_021ea514 ov019_021ea514_usa_m2c
#define SetEditorScrollToControlPosition ov019_021eb174_usa_m2c
#define GetDisplayObjectX target_0200eed4
#define GetDisplayObjectY target_0200eeec
/* NAMES END */
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
#include "wwdiy/microgame_play.h"  /* gScreens (data_020c94f4) */

/* gScreens[SCREEN_MAIN].bgScroll[0] and [3]: the x/y scroll of main BG0 and BG3. */
s16 GetDisplayObjectX();
s16 GetDisplayObjectY();

/* Scrolls the two main-screen layers so that `anchor` sits at the origin,
 * and moves both list panels to the anchor's x (y 0). */
void SetEditorScrollFromControlOffset(MicrogameEditor *editor, EditorControl *anchor) {
    gScreens[SCREEN_MAIN].bgScroll[0][0] = (s32) (0 - (anchor->x + anchor->originX));
    gScreens[SCREEN_MAIN].bgScroll[0][1] = (s32) (0 - (anchor->y + anchor->originY));
    gScreens[SCREEN_MAIN].bgScroll[3][0] = (s32) (0 - (anchor->x + anchor->originX));
    gScreens[SCREEN_MAIN].bgScroll[3][1] = (s32) (0 - (anchor->y + anchor->originY));
    editor->listPanelB.x = (s16) (anchor->x + anchor->originX);
    editor->listPanelA.x = (s16) (anchor->x + anchor->originX);
    editor->listPanelB.y = 0;
    editor->listPanelA.y = 0;
}

/* As SetEditorScrollToControlPosition, with the list scroll (8 pixels per
 * row) added to y. */
void SetEditorScrollToControlWithRowOffset(MicrogameEditor *editor, EditorControl *anchor) {
    gScreens[SCREEN_MAIN].bgScroll[0][0] = (s32) (0 - GetDisplayObjectX(anchor));
    gScreens[SCREEN_MAIN].bgScroll[0][1] = (s32) (0 - (GetDisplayObjectY(anchor) + (s16) (editor->listScrollTarget * 8)));
    gScreens[SCREEN_MAIN].bgScroll[3][0] = (s32) (0 - GetDisplayObjectX(anchor));
    gScreens[SCREEN_MAIN].bgScroll[3][1] = (s32) (0 - (GetDisplayObjectY(anchor) + (s16) (editor->listScrollTarget * 8)));
    editor->listPanelB.x = GetDisplayObjectX(anchor);
    editor->listPanelB.y = (s16) (GetDisplayObjectY(anchor) + (s16) (editor->listScrollTarget * 8));
    editor->listPanelA.x = GetDisplayObjectX(anchor);
    editor->listPanelA.y = (s16) (GetDisplayObjectY(anchor) + (s16) (editor->listScrollTarget * 8));
}

/* Clamps *value to [min, max]. */
void ClampInt_021ea514(s32 *value, s32 min, s32 max) {
    if (*value < min) {
        *value = min;
    }
    if (*value > max) {
        *value = max;
    }
}

/* Scrolls the two main-screen layers so that `anchor` sits at the origin,
 * and moves both list panels to the anchor's absolute position. */
void SetEditorScrollToControlPosition(MicrogameEditor *editor, EditorControl *anchor) {
    gScreens[SCREEN_MAIN].bgScroll[0][0] = (s32) (0 - GetDisplayObjectX(anchor));
    gScreens[SCREEN_MAIN].bgScroll[0][1] = (s32) (0 - GetDisplayObjectY(anchor));
    gScreens[SCREEN_MAIN].bgScroll[3][0] = (s32) (0 - GetDisplayObjectX(anchor));
    gScreens[SCREEN_MAIN].bgScroll[3][1] = (s32) (0 - GetDisplayObjectY(anchor));
    editor->listPanelB.x = GetDisplayObjectX(anchor);
    editor->listPanelB.y = GetDisplayObjectY(anchor);
    editor->listPanelA.x = GetDisplayObjectX(anchor);
    editor->listPanelA.y = GetDisplayObjectY(anchor);
}
