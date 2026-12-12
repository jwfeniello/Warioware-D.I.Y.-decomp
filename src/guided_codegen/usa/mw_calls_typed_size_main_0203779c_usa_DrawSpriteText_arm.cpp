/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawSpriteText_0203779c main_0203779c_usa_DrawSpriteText
#define GetSpriteTileNumber target_0200aa84
#define NNS_G2dCharCanvasInitForOBJ1D target_0208b0c4
#define NNSi_G2dGetTextDirection target_02037360
#define NNSi_G2dTextCanvasDrawText target_0208b7c8
#define GetUtf8SequenceLength target_020011ec
#define NNSi_G2dFontGetTextWidth target_0208a1cc
/* NAMES END */
#include "wwdiy/scene.h"
typedef unsigned char u8;
struct Direction {
  signed char x, y;
};
#include "src/guided_codegen/usa/prompt_char_canvas.h"
extern "C" {
// (image): the OBJ character number of the sprite image's first tile.
int GetSpriteTileNumber(u8 *);
// (canvas, characters, width, height, colour bits): a character canvas
// over OBJ characters in 1D mapping.
void NNS_G2dCharCanvasInitForOBJ1D(CharCanvas *, u8 *, int, int, int);
// NNS_G2dTextCanvasInit: (text canvas, character canvas, font, spacing x, y).
void target_0203734c(TextCanvas *, CharCanvas *, void *, int, int);
Direction NNSi_G2dGetTextDirection(void *);
// (canvas, x, y, colour, alignment flags, text, direction).
void NNSi_G2dTextCanvasDrawText(TextCanvas *, int, int, int, int, const char *, Direction);
// The bytes of the UTF-8 character `text` starts with.
int GetUtf8SequenceLength(const char *);
// (font, spacing, text): the width of the text in pixels.
int NNSi_G2dFontGetTextWidth(void *, int, const char *);
}
#define TEXT_COLOR_BITS 4
// Text placement flags, probably NNS_G2D_VERTICALORIGIN_MIDDLE with
// NNS_G2D_HORIZONTALORIGIN_CENTER (centred on x, y) or _LEFT (starting at
// x), and NNS_G2D_HORIZONTALALIGN_CENTER.
#define TEXT_CENTRED 0x212
#define TEXT_FROM_LEFT 0x20a

#define GLYPH_CELL 6               // each character is centred in 6 pixels
#define GLYPH_STEP 11              // pixels from one character to the next

// Draws `text` with `font` into a width x height-character sprite image,
// one character at a time from `x`, each centred in a GLYPH_CELL-pixel
// cell, GLYPH_STEP pixels apart, vertically centred, colour 1. Stops at
// the end of the text (or a bad UTF-8 sequence).
extern "C" void DrawSpriteText_0203779c(SceneSprite *sprite, const char *text,
                                        void *font, int width,
                                        int height, int x) {
  CharCanvas characters;
  TextCanvas canvas;
  int tile = GetSpriteTileNumber(sprite->image);
  unsigned base = ((sprite->target & (GRAPHICS_MAIN_ENGINE | GRAPHICS_SUB_ENGINE)) ==
                   GRAPHICS_MAIN_ENGINE)
                      ? SCENE_MAIN_OBJ_VRAM + tile * SCENE_OBJ_TILE_BYTES
                      : SCENE_SUB_OBJ_VRAM + tile * SCENE_OBJ_TILE_BYTES;
  NNS_G2dCharCanvasInitForOBJ1D(&characters, (u8 *)base, width, height, TEXT_COLOR_BITS);
  characters.methods->clear(&characters, 0);
  int middle = height * 8 / 2;
  while (true) {
    int count = GetUtf8SequenceLength(text);
    if (count <= 0 || count >= 4)
      break;
    char glyph[4];
    for (int i = 0; i < count; i++)
      glyph[i] = *text++;
    glyph[count] = 0;
    target_0203734c(&canvas, &characters, font, GLYPH_CELL, 1);
    int extent = NNSi_G2dFontGetTextWidth(canvas.font, canvas.horizontalSpacing, glyph);
    NNSi_G2dTextCanvasDrawText(&canvas, x + ((GLYPH_CELL - extent) / 2 + 2), middle + 1, 1,
                               TEXT_FROM_LEFT, glyph, NNSi_G2dGetTextDirection(canvas.font));
    x += GLYPH_STEP;
  }
}
