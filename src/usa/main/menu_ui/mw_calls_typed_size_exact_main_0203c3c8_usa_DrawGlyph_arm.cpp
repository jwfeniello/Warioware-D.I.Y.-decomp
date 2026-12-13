/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawKeyboardGlyph main_0203c3c8_usa_DrawGlyph
#define NNS_G2dFontGetCharWidthsFromIndex target_0208a060
#define FillCanvas target_01ff8398
#define CopyClampedBufferRange target_01ff8488
#define CopyCanvasToVram target_01ff8724
#define NNS_G2dFontFindGlyphIndex target_0208a018
#define GetSpriteTileNumber target_0200aa84
#define SetCanvasPixel target_01ff89bc
#define QueueCanvasToVram target_01ff87cc
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;
typedef unsigned short u16;

/* NitroSystem's font (NNSG2dFont): its resource and the function that
 * reads one character code from a string and moves past it. */
struct Font {
    u8 *resource;
    int (*nextCharacter)(u8 **);
};
/* The resource's glyph block (NNSG2dFontGlyph), at resource + 8: cell
 * width and height in bytes 0 and 1, the bytes per glyph at 2, the 1-bit
 * glyph images from 8. Read through the pointer each time, as retail does. */
#define GLYPHS(font) (*(u8 **)((font)->resource + 8))
#define GLYPH_CELL_WIDTH(glyphs) ((glyphs)[0])
#define GLYPH_CELL_HEIGHT(glyphs) ((glyphs)[1])
#define GLYPH_BYTES(glyphs) (*(u16 *)((glyphs) + 2))
#define GLYPH_IMAGES 8
#define NO_GLYPH 0xffff
/* VRAM target: main engine OBJ (canvas.h). */
#define KEY_TARGET (GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ)

extern "C" {
int NNS_G2dFontFindGlyphIndex(Font *, int);
/* Returns the glyph's NNSG2dCharWidths: left, glyph width, char width. */
u8 *NNS_G2dFontGetCharWidthsFromIndex(Font *, int);
int GetSpriteTileNumber(void *);
void FillCanvas(CanvasSurface *, int);
/* (image, ?, source pixels, ?, bytes): copies pixels into the image. */
void CopyClampedBufferRange(CanvasSurface *, int, u8 *, int, int);
void SetCanvasPixel(CanvasSurface *, int, int, int);
void CopyCanvasToVram(CanvasSurface *, int, int);
void QueueCanvasToVram(CanvasSurface *, int, int);
}

/* Draws the next character of `*text` (after any line breaks, which are
 * skipped) centred into the 16 x 16 `image` and sends it to `sprite`'s main
 * OBJ characters, at once or queued (`queue`). The image starts empty
 * (`clear`) or as the keyboard's pressed or normal key face; the glyph's
 * pixels are drawn in colour 1. A character the font lacks sends an empty
 * image. Advances `*text`. */
extern "C" void DrawKeyboardGlyph(Keyboard *keyboard, MenuSprite *sprite, int clear, int pressed,
                          CanvasSurface *image, Font *font, u8 **text, u8 queue) {
    while (**text == '\r' || **text == '\n')
        (*text)++;
    int code = font->nextCharacter(text);
    int glyph = NNS_G2dFontFindGlyphIndex(font, code);
    int tile = GetSpriteTileNumber(sprite->image);
    if (glyph == NO_GLYPH) {
        FillCanvas(image, 0);
        CopyCanvasToVram(image, KEY_TARGET, tile * SCENE_OBJ_TILE_BYTES);
        return;
    }
    u8 *glyphs = GLYPHS(font);
    u8 *bits = glyphs + GLYPH_IMAGES + glyph * GLYPH_BYTES(glyphs);
    if (glyph == NO_GLYPH || bits == 0) /* the repeated test is in the retail code */
        return;
    NNS_G2dFontGetCharWidthsFromIndex(font, glyph);
    unsigned height = GLYPH_CELL_HEIGHT(GLYPHS(font));
    u8 *widths = NNS_G2dFontGetCharWidthsFromIndex(font, glyph);
    int left = 7 - ((unsigned)widths[1] >> 1);
    int top = 8 - (height >> 1);
    if (clear)
        FillCanvas(image, 0);
    else if (pressed)
        CopyClampedBufferRange(image, 0, keyboard->keyFacePressed.pixels, 0,
                               keyboard->keyFacePressed.size);
    else
        CopyClampedBufferRange(image, 0, keyboard->keyFace.pixels, 0, keyboard->keyFace.size);
    int row = 0;
    int bit = 0;
    for (; row < GLYPH_CELL_HEIGHT(GLYPHS(font)); row++) {
        for (int column = 0; column < GLYPH_CELL_WIDTH(GLYPHS(font)); column++) {
            if ((u8)(*bits << bit) & 0x80)
                SetCanvasPixel(image, left + column, top + row, 1);
            if (bit == 7) {
                bit = 0;
                bits++;
            } else {
                bit++;
            }
        }
    }
    if (queue)
        QueueCanvasToVram(image, KEY_TARGET, tile * SCENE_OBJ_TILE_BYTES);
    else
        CopyCanvasToVram(image, KEY_TARGET, tile * SCENE_OBJ_TILE_BYTES);
}
