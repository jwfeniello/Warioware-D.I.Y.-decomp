/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawAlignedSpriteLabel main_02041598_usa_DrawAlignedSpriteLabel
#define DrawOutlinedText target_02042c28
#define gFont target_021a0a38
#define GetSpriteTileNumber target_0200aa84
#define NNS_G2dCharCanvasInitForOBJ1D target_0208b0c4
#define NNS_G2dTextCanvasInit target_0203734c
#define GetTextMaxLineWidth target_0200b738
/* NAMES END */
#include "wwdiy/menu_ui.h"
#include "src/guided_codegen/usa/text_direction.h"
extern "C" {
/* The second font (gFont is the first). */
extern u8 target_021a0a30[];
int GetSpriteTileNumber(u8 *);
void NNS_G2dCharCanvasInitForOBJ1D(CharCanvas *, u8 *, int, int, int),
    NNS_G2dTextCanvasInit(TextCanvas *, CharCanvas *, void *, int, int);
int GetTextMaxLineWidth(void *, int, const char *);
void DrawOutlinedText(CreationCase *, TextCanvas *, const char *, int, int, u8, u8, u8);
}

/* Draws one line of text into a sprite's OBJ characters (width x height
 * characters, in main or sub OBJ VRAM by the sprite's target), cleared
 * first: centred, or with `align` its centre at the right edge less half
 * its width (right-aligned), vertically centred; `altFont` picks the
 * second font. The three style arguments go to DrawOutlinedText. */
extern "C" void DrawAlignedSpriteLabel(
    CreationCase *box, MenuSprite *sprite, const char *text, int width, int height, u8 style1,
    u8 style2, u8 style3, u8 align, u8 altFont) {
  CharCanvas chars;
  TextCanvas canvas;
  int tile = GetSpriteTileNumber(sprite->image);
  unsigned base = ((sprite->target & 0x30) == GRAPHICS_MAIN_ENGINE)
                      ? SCENE_MAIN_OBJ_VRAM + tile * SCENE_OBJ_TILE_BYTES
                      : SCENE_SUB_OBJ_VRAM + tile * SCENE_OBJ_TILE_BYTES;
  void *font = altFont ? target_021a0a30 : gFont;
  NNS_G2dCharCanvasInitForOBJ1D(&chars, (u8 *)base, width, height, MENU_CHAR_COLORMODE_16);
  chars.methods->clear(&chars, 0);
  NNS_G2dTextCanvasInit(&canvas, &chars, font, 0, 2);
  int x;
  if (!align)
    x = (width * 8) / 2;
  else {
    int length = GetTextMaxLineWidth(font, 0, text);
    x = (width * 8 - length) + length / 2;
  }
  DrawOutlinedText(box, &canvas, text, x, height * 8 / 2 + 1, style1, style2,
                  style3);
}
