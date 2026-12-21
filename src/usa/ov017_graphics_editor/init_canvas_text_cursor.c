typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

s32 GetSpriteTileNumber(void *);
void FillCanvas(void *, s32);
void QueueCanvasToVram(void *, s32, s32);

/* Sets up the text tool's glyph: a 16x16 selection, the glyph surface
 * cleared and then filled from the sprite tiles of widget 3 of 0xD8B8
 * (128 bytes per tile number). */
void InitCanvasTextCursor(GraphicsEditor *editor) {
    editor->selectionWidth = 0x10;
    editor->selectionHeight = 0x10;
    editor->selectionData = 0;
    FillCanvas(&editor->glyphSurface, 0);
    QueueCanvasToVram(&editor->glyphSurface, GRAPHICS_SPRITE_VRAM, GetSpriteTileNumber(editor->toolPanel[3].image) << 7);
    editor->glyphReady = 1;
    editor->glyphVramTarget = GRAPHICS_SPRITE_VRAM;
}
