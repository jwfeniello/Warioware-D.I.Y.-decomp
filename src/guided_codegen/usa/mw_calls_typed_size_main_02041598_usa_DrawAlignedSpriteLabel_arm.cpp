/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawAlignedSpriteLabel main_02041598_usa_DrawAlignedSpriteLabel
#define gFont target_021a0a38
#define GetSpriteTileNumber target_0200aa84
#define NNS_G2dCharCanvasInitForOBJ1D target_0208b0c4
#define NNS_G2dTextCanvasInit target_0203734c
#define GetTextMaxLineWidth target_0200b738
#define DrawSpriteLabelText target_02042c28
/* NAMES END */
#include "src/guided_codegen/usa/text_direction.h"
extern "C" {
extern u8 gFont[], target_021a0a30[];
int GetSpriteTileNumber(u8 *);
void NNS_G2dCharCanvasInitForOBJ1D(CharCanvas *, u8 *, int, int, int),
    NNS_G2dTextCanvasInit(TextCanvas *, CharCanvas *, void *, int, int);
int GetTextMaxLineWidth(void *, int, const char *);
void DrawSpriteLabelText(u8 *, TextCanvas *, const char *, int, int, u8, u8, u8);
}

extern "C" void DrawAlignedSpriteLabel(
    u8 *scene, u8 *sprite, const char *text, int width, int height, u8 style1,
    u8 style2, u8 style3, u8 align, u8 altFont) {
  CharCanvas chars;
  TextCanvas canvas;
  int tile = GetSpriteTileNumber(sprite + 0xc8);
  unsigned base = ((*(short *)(sprite + 0x16c) & 0x30) == 0x10)
                      ? 0x6400000 + tile * 128
                      : 0x6600000 + tile * 128;
  void *font = altFont ? target_021a0a30 : gFont;
  NNS_G2dCharCanvasInitForOBJ1D(&chars, (u8 *)base, width, height, 4);
  chars.methods->clear(&chars, 0);
  NNS_G2dTextCanvasInit(&canvas, &chars, font, 0, 2);
  int x;
  if (!align)
    x = (width * 8) / 2;
  else {
    int length = GetTextMaxLineWidth(font, 0, text);
    x = (width * 8 - length) + length / 2;
  }
  DrawSpriteLabelText(scene, &canvas, text, x, height * 8 / 2 + 1, style1, style2,
                  style3);
}
