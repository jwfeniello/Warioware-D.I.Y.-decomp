/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawMoveModeIconSprite ov019_021f75ac_usa_layout
#define QueueCanvasToVramDmaCopy target_01ff87fc
#define ReadRuleBits target_0202d690
#define ClampUnsigned_021e389c target_021e389c
#define ClearFlagAndRefresh_0200d49c target_0200d49c
#define AnimateEditorSlotControlMove target_021fd270
#define GetSpriteTileNumber target_0200aa84
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

void QueueCanvasToVramDmaCopy(CanvasSurface *, s32 vramTarget, s32 source, s32 destination, s32 size);
void ClearFlagAndRefresh_0200d49c(void *animation);
void AnimateEditorSlotControlMove(MicrogameEditor *, s32, s32);
s32 GetSpriteTileNumber(void *image);
s32 ReadRuleBits(void *bits, s32 start, s32 width);
u32 ClampUnsigned_021e389c(u32 value, u32 low, u32 high);

/* Target of QueueCanvasToVramDmaCopy: sub-screen OBJ tiles. */
#define SUB_OBJ (GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ)
/* ActionKind ACTION_MOVE (wwdiy/microgame_engine.h); its mode is in bits
 * 4-7 (enum MoveMode, 0-5). */
#define ACTION_KIND_MOVE 1
/* Icons 23-28 of editor image 2 show the six move modes. */
#define MOVE_MODE_ICONS 0x17

/* When the action being edited is a move action, shows the icon of its
 * move mode (icon 23 + mode, mode clamped to 0-5) on controlsEDB0[0],
 * restarts the control's animation and sets its CONTROL_ENABLED bit. */
void DrawMoveModeIconSprite(MicrogameEditor *editor) {
    u32 mode;

    if (ClampUnsigned_021e389c(ReadRuleBits(&editor->editingRule.actions[editor->actionIndex], 0, 4), 0, 7) != ACTION_KIND_MOVE) {
        return;
    }
    mode = ClampUnsigned_021e389c(ReadRuleBits(&editor->editingRule.actions[editor->actionIndex], 4, 4), 0, 5);
    QueueCanvasToVramDmaCopy(EDITOR_IMAGE(editor, 2), SUB_OBJ, (mode + MOVE_MODE_ICONS) * EDITOR_ICON_BYTES, GetSpriteTileNumber(editor->controlsEDB0[0].image) << 7, EDITOR_ICON_BYTES);
    AnimateEditorSlotControlMove(editor, 0, 1);
    ClearFlagAndRefresh_0200d49c(editor->controlsEDB0[0].animation);
    editor->controlsEDB0[0].inputFlags = (u8) ((editor->controlsEDB0[0].inputFlags & ~CONTROL_ENABLED) | CONTROL_ENABLED);
}
