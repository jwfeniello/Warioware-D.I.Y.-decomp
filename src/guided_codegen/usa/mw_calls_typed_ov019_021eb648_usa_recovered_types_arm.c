/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NudgeEditorObjectPositionWithDpad ov019_021eb648_usa_recovered_types
#define gKeyInput target_020c975c
#define ClampS16_021eb858 target_021eb858
#define SetEditorObjectPositionClamped target_021fb9cc
#define ResetEditorStageControls target_022011e0
#define UpdatePopupSideArrows target_021fc800
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

/* The key input state: +0 keys held, +8 keys repeating, +0x78 nonzero
 * while key input is read. */
extern u8 gKeyInput[];
#define KEYS_ENABLED (*(u8 *)(gKeyInput + 0x78))
#define KEYS_HELD (*(s32 *)(gKeyInput + 0))
#define KEYS_REPEAT (*(s32 *)(gKeyInput + 8))
/* DS key bits. */
#define KEY_A 0x1
#define KEY_B 0x2
#define KEY_RIGHT 0x10
#define KEY_LEFT 0x20
#define KEY_UP 0x40
#define KEY_DOWN 0x80
#define KEY_R 0x100
#define KEY_L 0x200
#define KEY_X 0x400
#define KEY_Y 0x800

/* Positions are kept within +-511 pixels. */
#define POSITION_LIMIT 0x1FF

void ClampS16_021eb858(s16 *, s32, s16);
void SetEditorObjectPositionClamped(MicrogameEditor *, s16 x, s16 y, s32);
void UpdatePopupSideArrows(void *);
void ResetEditorStageControls(MicrogameEditor *, s32);

/* pad2B854, read unsigned: the signed field compiles to ldrsb. */
#define RETURNING (*(u8 *)&editor->pad2B854)

/* Per-frame key control of an object's position while `panel` is shown
 * and idle: counts pad2B828 up to 120 and, when it gets there, runs
 * ResetEditorStageControls (drawing the overlay when referenceSprite is hidden).
 * While the panel is held it only re-applies the position. Otherwise the
 * d-pad or A/B/X/Y moves the position (areaLeft, areaTop) by 1 pixel, or
 * by 8 and snapped to the 8-pixel grid while L or R is held, clamps it to
 * +-511 and applies it. With no key held, and sceneControlC84 not
 * enabled, it updates the popup side arrows. */
void NudgeEditorObjectPositionWithDpad(MicrogameEditor *editor, EditorPanel *panel) {
    s32 frames;
    s32 repeat;
    s32 held;
    s32 step;
    s32 drawOverlay;
    s32 heldAfter;

    if (RETURNING != 0) {
        return;
    }
    if (((u32) (editor->control.flags << 0x18) >> 0x1F) != 0) {
        return;
    }
    if (((struct { unsigned char : 7; unsigned char flag : 1; } *)&panel->flags)->flag != 0) {
        return;
    }
    if (((struct { unsigned char : 3; unsigned char flag : 1; } *)&panel->flags)->flag == 0) {
        return;
    }
    frames = editor->pad2B828;
    if (frames < 0x78) {
        editor->pad2B828 = frames + 1;
    }
    if (editor->pad2B828 == 0x78) {
        if (((u32) (editor->referenceSprite.flags << 0x1C) >> 0x1F) == 0) {
            drawOverlay = 1;
        } else {
            drawOverlay = 0;
        }
        ResetEditorStageControls(editor, drawOverlay);
    }
    if (((u32) (panel->touchState << 0x19) >> 0x1F) != 0) {
        SetEditorObjectPositionClamped(editor, editor->areaLeft, editor->areaTop, 0);
        return;
    }
    if (KEYS_ENABLED != 0) {
        repeat = KEYS_REPEAT;
    } else {
        repeat = 0;
    }
    if (KEYS_ENABLED != 0) {
        held = KEYS_HELD;
    } else {
        held = 0;
    }
    if (held & (KEY_L | KEY_R)) {
        step = 8;
    } else {
        step = 1;
    }
    if ((repeat & KEY_UP) || (repeat & KEY_X)) {
        editor->areaTop -= step;
    }
    if ((repeat & KEY_DOWN) || (repeat & KEY_B)) {
        editor->areaTop += step;
    }
    if ((repeat & KEY_RIGHT) || (repeat & KEY_A)) {
        editor->areaLeft += step;
    }
    if ((repeat & KEY_LEFT) || (repeat & KEY_Y)) {
        editor->areaLeft -= step;
    }
    if (step == 8) {
        editor->areaLeft = (editor->areaLeft + 4) & ~7;
        editor->areaTop = (editor->areaTop + 4) & ~7;
    }
    ClampS16_021eb858(&editor->areaLeft, -POSITION_LIMIT, (s16) (0xFFFFFE01U >> 0x17));
    ClampS16_021eb858(&editor->areaTop, -POSITION_LIMIT, (s16) (0xFFFFFE01U >> 0x17));
    SetEditorObjectPositionClamped(editor, editor->areaLeft, editor->areaTop, 1);
    if (KEYS_ENABLED != 0) {
        heldAfter = KEYS_HELD;
    } else {
        heldAfter = 0;
    }
    if (heldAfter != 0) {
        return;
    }
    if (((u32) (editor->sceneControlC84.inputFlags << 0x1F) >> 0x1F) != 0) {
        return;
    }
    UpdatePopupSideArrows(editor);
}
