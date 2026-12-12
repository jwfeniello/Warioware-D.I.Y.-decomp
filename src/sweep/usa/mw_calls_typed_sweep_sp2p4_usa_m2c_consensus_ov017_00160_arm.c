/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitCanvasTextCursor ov017_021f12a8_usa_m2c_consensus_sweep_sp2p4_natural
#define GetSpriteTileNumber target_0200aa84
#define FillBufferRange target_01ff8398
#define CopyTilesWithDefault target_01ff87cc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

s32 GetSpriteTileNumber(void *);
void FillBufferRange(void *, s32);
void CopyTilesWithDefault(void *, s32, s32);

/* Sets up the text tool's glyph: a 16x16 selection, the glyph surface
 * cleared and then filled from the sprite tiles of widget 3 of 0xD8B8
 * (128 bytes per tile number). */
void InitCanvasTextCursor(GraphicsEditor *editor) {
    editor->selectionWidth = 0x10;
    editor->selectionHeight = 0x10;
    editor->selection1DE4C = 0;
    FillBufferRange(&editor->glyphSurface, 0);
    CopyTilesWithDefault(&editor->glyphSurface, GRAPHICS_SPRITE_VRAM, GetSpriteTileNumber(editor->widgetsD8B8[3].image) << 7);
    editor->glyphReady = 1;
    editor->glyphVramTarget = GRAPHICS_SPRITE_VRAM;
}
