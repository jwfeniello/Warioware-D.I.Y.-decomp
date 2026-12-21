typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

s32 InitCanvasSurface();
s32 QueueCanvasToVram();
s32 QueueCanvasToVramDmaCopy();
s32 JumpMotionToEnd();
s32 MIi_CpuCopy32();
s32 AnimateEditorSlotControlMove();
s32 GetSpriteTileNumber();
s32 GetCanvasPixelAddress();
s32 ReadRuleBits();
u32 ClampRuleValue();

/* Target of QueueCanvasToVramDmaCopy: sub-screen OBJ tiles. */
#define SUB_OBJ (GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ)

/* Makes editor image 4 a 28-tile wide, `heightTiles` high surface, fills
 * it with the pixels of image 3 from tile row `row` on, and copies it to
 * VRAM `target` at tile `tile`. The size and pixels are read through a
 * volatile pointer in this order; plain reads compile differently. */
void LoadEditorPanelTiles_Surface25A0(MicrogameEditor *editor, s32 target, s32 tile, s32 row, s32 heightTiles) {
    s32 size;
    s32 pixels;

    InitCanvasSurface(EDITOR_IMAGE(editor, 4), 0x1C, heightTiles);
    size = ((volatile CanvasSurface *)EDITOR_IMAGE(editor, 4))->size;
    pixels = (s32) ((volatile CanvasSurface *)EDITOR_IMAGE(editor, 4))->pixels;
    MIi_CpuCopy32(GetCanvasPixelAddress(EDITOR_IMAGE(editor, 3), 0, row * CANVAS_TILE), pixels, size);
    QueueCanvasToVram(EDITOR_IMAGE(editor, 4), target, tile * CANVAS_TILE_BYTES_4BPP);
}

/* The same with editor image 5. */
void LoadEditorPanelTiles_Surface25C8(MicrogameEditor *editor, s32 target, s32 tile, s32 row, s32 heightTiles) {
    s32 size;
    s32 pixels;

    InitCanvasSurface(EDITOR_IMAGE(editor, 5), 0x1C, heightTiles);
    size = ((volatile CanvasSurface *)EDITOR_IMAGE(editor, 5))->size;
    pixels = (s32) ((volatile CanvasSurface *)EDITOR_IMAGE(editor, 5))->pixels;
    MIi_CpuCopy32(GetCanvasPixelAddress(EDITOR_IMAGE(editor, 3), 0, row * CANVAS_TILE), pixels, size);
    QueueCanvasToVram(EDITOR_IMAGE(editor, 5), target, tile * CANVAS_TILE_BYTES_4BPP);
}

/* Copies icon `icon` of editor image 2 into the sprite tiles of
 * `control` (EDITOR_ICON_BYTES, sub-screen OBJ VRAM). */
#define COPY_ICON(editor, icon, control)     QueueCanvasToVramDmaCopy(EDITOR_IMAGE(editor, 2), SUB_OBJ, (icon) * EDITOR_ICON_BYTES,                              GetSpriteTileNumber((control)->image) << 7, EDITOR_ICON_BYTES)

/* Shows icon 7 on control EDB0[2] and sets its CONTROL_ENABLED bit. */
void LoadEditorPanelTiles1180(MicrogameEditor *editor) {
    COPY_ICON(editor, 7, &editor->controlsEDB0[2]);
    editor->controlsEDB0[2].inputFlags = (u8) ((editor->controlsEDB0[2].inputFlags & ~CONTROL_ENABLED) | CONTROL_ENABLED);
}

/* Shows icon 8 on control EDB0[2] and sets its CONTROL_ENABLED bit. */
void LoadEditorPanelTiles1400(MicrogameEditor *editor) {
    COPY_ICON(editor, 8, &editor->controlsEDB0[2]);
    editor->controlsEDB0[2].inputFlags = (u8) ((editor->controlsEDB0[2].inputFlags & ~CONTROL_ENABLED) | CONTROL_ENABLED);
}

/* Shows the icon of the kind of the condition being edited (icons 8-14,
 * kind clamped to 0-6) on control EDB0[1] and restarts its animation. */
void ShowConditionKindIcon(MicrogameEditor *editor) {
    u32 kind;

    kind = ClampRuleValue(ReadRuleBits((s32) &editor->editingRule.conditions[editor->conditionIndex], 0, 4), 0, CONDITION_OUTCOME);
    COPY_ICON(editor, kind + 8, &editor->controlsEDB0[1]);
    AnimateEditorSlotControlMove(editor, 1, 2);
    JumpMotionToEnd(editor->controlsEDB0[1].animation);
    editor->controlsEDB0[1].inputFlags = (u8) ((editor->controlsEDB0[1].inputFlags & ~CONTROL_ENABLED) | CONTROL_ENABLED);
}

/* Shows the icon of the kind of the action being edited (icons 14-21,
 * kind clamped to 0-7) on control EDB0[1] and restarts its animation. */
void ShowActionKindIcon(MicrogameEditor *editor) {
    u32 kind;

    kind = ClampRuleValue(ReadRuleBits(&editor->editingRule.actions[editor->actionIndex], 0, 4), 0, 7);
    COPY_ICON(editor, kind + 0xE, &editor->controlsEDB0[1]);
    AnimateEditorSlotControlMove(editor, 1, 2);
    JumpMotionToEnd(editor->controlsEDB0[1].animation);
    editor->controlsEDB0[1].inputFlags = (u8) ((editor->controlsEDB0[1].inputFlags & ~CONTROL_ENABLED) | CONTROL_ENABLED);
}

/* Shows icon 21 on control EDB0[2] and sets its CONTROL_ENABLED bit. */
void LoadEditorPanelTiles3480(MicrogameEditor *editor) {
    COPY_ICON(editor, 21, &editor->controlsEDB0[2]);
    editor->controlsEDB0[2].inputFlags = (u8) ((editor->controlsEDB0[2].inputFlags & ~CONTROL_ENABLED) | CONTROL_ENABLED);
}

/* Shows icon 22 on control EDB0[1] and sets its CONTROL_ENABLED bit. */
void LoadEditorPanelTiles3700(MicrogameEditor *editor) {
    COPY_ICON(editor, 22, &editor->controlsEDB0[1]);
    editor->controlsEDB0[1].inputFlags = (u8) ((editor->controlsEDB0[1].inputFlags & ~CONTROL_ENABLED) | CONTROL_ENABLED);
}
