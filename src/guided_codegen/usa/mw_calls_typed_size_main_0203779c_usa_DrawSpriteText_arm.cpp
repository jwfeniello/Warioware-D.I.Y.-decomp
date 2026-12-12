/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawSpriteText_0203779c main_0203779c_usa_DrawSpriteText
#define GetSpriteTileNumber target_0200aa84
#define NNS_G2dCharCanvasInitForOBJ1D target_0208b0c4
#define SetRect_0203734c target_0203734c
#define NNSi_G2dGetTextDirection target_02037360
#define NNSi_G2dTextCanvasDrawText target_0208b7c8
#define GetUtf8SequenceLength target_020011ec
#define NNSi_G2dFontGetTextWidth target_0208a1cc
/* NAMES END */
typedef unsigned char u8;
struct Direction {
  signed char x, y;
};
#include "src/guided_codegen/usa/prompt_char_canvas.h"
extern "C" {
extern u8 target_021a0a38[];
int GetSpriteTileNumber(u8 *);
void NNS_G2dCharCanvasInitForOBJ1D(CharCanvas *, u8 *, int, int, int);
void SetRect_0203734c(TextCanvas *, CharCanvas *, void *, int, int);
Direction NNSi_G2dGetTextDirection(void *);
void NNSi_G2dTextCanvasDrawText(TextCanvas *, int, int, int, int, const char *, Direction);
int GetUtf8SequenceLength(const char *);
int NNSi_G2dFontGetTextWidth(void *, int, const char *);
}

extern "C" void DrawSpriteText_0203779c(u8 *sprite, const char *text,
                                                 void *font, int width,
                                                 int height, int x) {
  CharCanvas characters;
  TextCanvas canvas;
  int tile = GetSpriteTileNumber(sprite + 0xc8);
  unsigned base = ((*(short *)(sprite + 0x16c) & 0x30) == 0x10)
                      ? 0x6400000 + tile * 128
                      : 0x6600000 + tile * 128;
  NNS_G2dCharCanvasInitForOBJ1D(&characters, (u8 *)base, width, height, 4);
  characters.methods->clear(&characters, 0);
  int midpoint = height * 8 / 2;
  while (true) {
    int count = GetUtf8SequenceLength(text);
    if (count <= 0 || count >= 4)
      break;
    char glyph[4];
    for (int i = 0; i < count; i++)
      glyph[i] = *text++;
    glyph[count] = 0;
    SetRect_0203734c(&canvas, &characters, font, 6, 1);
    int extent = NNSi_G2dFontGetTextWidth(canvas.font, canvas.horizontalSpacing, glyph);
    NNSi_G2dTextCanvasDrawText(&canvas, x + ((6 - extent) / 2 + 2), midpoint + 1, 1, 0x20a,
                    glyph, NNSi_G2dGetTextDirection(canvas.font));
    x += 11;
  }
}
