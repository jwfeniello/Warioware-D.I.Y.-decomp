/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetEditorScrollFromControlOffset ov019_021e9f94_usa_m2c
#define SetEditorScrollToControlWithRowOffset ov019_021eb220_usa_m2c
#define ClampInt_021ea514 ov019_021ea514_usa_m2c
#define SetEditorScrollToControlPosition ov019_021eb174_usa_m2c
#define GetAbsoluteX target_0200eed4
#define GetAbsoluteY target_0200eeec
/* NAMES END */
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#include "wwdiy/microgame_editor.h"

/* data_020c94f4 holds the background layer settings; words 0xB4/0xB8 and
 * 0xCC/0xD0 are the x/y scroll of two main-screen layers. */
extern M2C_UNK target_020c94f4;
s16 GetAbsoluteX();
s16 GetAbsoluteY();

/* Scrolls the two main-screen layers so that `anchor` sits at the origin,
 * and moves both list panels to the anchor's x (y 0). */
void SetEditorScrollFromControlOffset(MicrogameEditor *editor, EditorControl *anchor) {
    M2C_FIELD(&target_020c94f4, s32 *, 0xB4) = (s32) (0 - (anchor->x + anchor->originX));
    M2C_FIELD(&target_020c94f4, s32 *, 0xB8) = (s32) (0 - (anchor->y + anchor->originY));
    M2C_FIELD(&target_020c94f4, s32 *, 0xCC) = (s32) (0 - (anchor->x + anchor->originX));
    M2C_FIELD(&target_020c94f4, s32 *, 0xD0) = (s32) (0 - (anchor->y + anchor->originY));
    editor->listPanelB.x = (s16) (anchor->x + anchor->originX);
    editor->listPanelA.x = (s16) (anchor->x + anchor->originX);
    editor->listPanelB.y = 0;
    editor->listPanelA.y = 0;
}

/* As SetEditorScrollToControlPosition, with the list scroll (8 pixels per
 * row) added to y. */
void SetEditorScrollToControlWithRowOffset(MicrogameEditor *editor, EditorControl *anchor) {
    M2C_FIELD(&target_020c94f4, s32 *, 0xB4) = (s32) (0 - GetAbsoluteX(anchor));
    M2C_FIELD(&target_020c94f4, s32 *, 0xB8) = (s32) (0 - (GetAbsoluteY(anchor) + (s16) (editor->listScrollTarget * 8)));
    M2C_FIELD(&target_020c94f4, s32 *, 0xCC) = (s32) (0 - GetAbsoluteX(anchor));
    M2C_FIELD(&target_020c94f4, s32 *, 0xD0) = (s32) (0 - (GetAbsoluteY(anchor) + (s16) (editor->listScrollTarget * 8)));
    editor->listPanelB.x = GetAbsoluteX(anchor);
    editor->listPanelB.y = (s16) (GetAbsoluteY(anchor) + (s16) (editor->listScrollTarget * 8));
    editor->listPanelA.x = GetAbsoluteX(anchor);
    editor->listPanelA.y = (s16) (GetAbsoluteY(anchor) + (s16) (editor->listScrollTarget * 8));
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
    M2C_FIELD(&target_020c94f4, s32 *, 0xB4) = (s32) (0 - GetAbsoluteX(anchor));
    M2C_FIELD(&target_020c94f4, s32 *, 0xB8) = (s32) (0 - GetAbsoluteY(anchor));
    M2C_FIELD(&target_020c94f4, s32 *, 0xCC) = (s32) (0 - GetAbsoluteX(anchor));
    M2C_FIELD(&target_020c94f4, s32 *, 0xD0) = (s32) (0 - GetAbsoluteY(anchor));
    editor->listPanelB.x = GetAbsoluteX(anchor);
    editor->listPanelB.y = GetAbsoluteY(anchor);
    editor->listPanelA.x = GetAbsoluteX(anchor);
    editor->listPanelA.y = GetAbsoluteY(anchor);
}
