/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadEditorPanelTiles_Surface25A0 ov019_021f697c_usa_m2c_sweep_sp2p4_volatile
#define LoadEditorPanelTiles_Surface25C8 ov019_021f69e8_usa_m2c_sweep_sp2p4_volatile
#define LoadEditorPanelTiles1180 ov019_021f73c0_usa_m2c_sweep_sp2p4_byte
#define LoadEditorPanelTiles1400 ov019_021f7418_usa_m2c_sweep_sp2p4_byte
#define ShowConditionKindIcon ov019_021f7470_usa_m2c_sweep_sp2p4_byte
#define ShowActionKindIcon ov019_021f750c_usa_m2c_sweep_sp2p4_byte
#define LoadEditorPanelTiles3480 ov019_021f7684_usa_m2c_sweep_sp2p4_byte
#define LoadEditorPanelTiles3700 ov019_021f76dc_usa_m2c_sweep_sp2p4_byte
#define InitCanvasSurface target_01ff82f0
#define QueueCanvasToVram target_01ff87cc
#define QueueCanvasToVramDmaCopy target_01ff87fc
#define ClearFlagAndRefresh_0200d49c target_0200d49c
#define Copy32 target_02095540
#define AnimateEditorSlotControlMove target_021fd270
#define GetCanvasPixelAddress target_02012d44
#define ReadRuleBits target_0202d690
#define ClampUnsigned_021e389c target_021e389c
#define GetSpriteTileNumber target_0200aa84
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/microgame_editor.h"

 InitCanvasSurface();
 QueueCanvasToVram();
 QueueCanvasToVramDmaCopy();
 ClearFlagAndRefresh_0200d49c();
 Copy32();
 AnimateEditorSlotControlMove();
s32 GetSpriteTileNumber();
s32 GetCanvasPixelAddress();
s32 ReadRuleBits();
u32 ClampUnsigned_021e389c();

/* Target of QueueCanvasToVramDmaCopy: sub-screen OBJ tiles. */
#define SUB_OBJ (GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ)

/* Makes editor image 4 a 28-tile wide, `heightTiles` high surface, fills
 * it with the pixels of image 3 from tile row `row` on, and copies it to
 * VRAM `target` at tile `tile`. The size and pixels are read through a
 * volatile pointer in this order; plain reads compile differently. */
void LoadEditorPanelTiles_Surface25A0(MicrogameEditor *editor, M2C_UNK target, s32 tile, s32 row, s32 heightTiles) {
    s32 size;
    s32 pixels;

    InitCanvasSurface(EDITOR_IMAGE(editor, 4), 0x1C, heightTiles);
    size = ((volatile CanvasSurface *)EDITOR_IMAGE(editor, 4))->size;
    pixels = (s32) ((volatile CanvasSurface *)EDITOR_IMAGE(editor, 4))->pixels;
    Copy32(GetCanvasPixelAddress(EDITOR_IMAGE(editor, 3), 0, row * CANVAS_TILE), pixels, size);
    QueueCanvasToVram(EDITOR_IMAGE(editor, 4), target, tile * CANVAS_TILE_BYTES_4BPP);
}

/* The same with editor image 5. */
void LoadEditorPanelTiles_Surface25C8(MicrogameEditor *editor, M2C_UNK target, s32 tile, s32 row, s32 heightTiles) {
    s32 size;
    s32 pixels;

    InitCanvasSurface(EDITOR_IMAGE(editor, 5), 0x1C, heightTiles);
    size = ((volatile CanvasSurface *)EDITOR_IMAGE(editor, 5))->size;
    pixels = (s32) ((volatile CanvasSurface *)EDITOR_IMAGE(editor, 5))->pixels;
    Copy32(GetCanvasPixelAddress(EDITOR_IMAGE(editor, 3), 0, row * CANVAS_TILE), pixels, size);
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

    kind = ClampUnsigned_021e389c(ReadRuleBits((s32) &editor->editingRule.conditions[editor->conditionIndex], 0, 4), 0, CONDITION_OUTCOME);
    COPY_ICON(editor, kind + 8, &editor->controlsEDB0[1]);
    AnimateEditorSlotControlMove(editor, 1, 2);
    ClearFlagAndRefresh_0200d49c(editor->controlsEDB0[1].animation);
    editor->controlsEDB0[1].inputFlags = (u8) ((editor->controlsEDB0[1].inputFlags & ~CONTROL_ENABLED) | CONTROL_ENABLED);
}

/* Shows the icon of the kind of the action being edited (icons 14-21,
 * kind clamped to 0-7) on control EDB0[1] and restarts its animation. */
void ShowActionKindIcon(MicrogameEditor *editor) {
    u32 kind;

    kind = ClampUnsigned_021e389c(ReadRuleBits(&editor->editingRule.actions[editor->actionIndex], 0, 4), 0, 7);
    COPY_ICON(editor, kind + 0xE, &editor->controlsEDB0[1]);
    AnimateEditorSlotControlMove(editor, 1, 2);
    ClearFlagAndRefresh_0200d49c(editor->controlsEDB0[1].animation);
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
