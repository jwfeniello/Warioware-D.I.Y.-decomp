/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawSpriteLabel_021f17e0 ov019_021f17e0_usa_DrawSpriteLabel
#define NNSi_G2dGetTextDirection target_02037360
#define SetRect_0203734c target_0203734c
#define CopyTilesWithDefault target_01ff87cc
#define GetSpriteTileNumber target_0200aa84
#define NNS_G2dCharCanvasInitForOBJ1D target_0208b0c4
#define NNSi_G2dTextCanvasDrawText target_0208b7c8
/* NAMES END */
typedef unsigned char u8;
#include "src/guided_codegen/usa/prompt_char_canvas.h"
struct Direction {
  signed char x, y;
};
extern "C" {
extern u8 target_021a0a38[];
Direction NNSi_G2dGetTextDirection(void *);
void SetRect_0203734c(TextCanvas *, CharCanvas *, void *, int, int);
void CopyTilesWithDefault(u8 *, int, int);
}
extern "C" {
int GetSpriteTileNumber(u8 *);
void NNS_G2dCharCanvasInitForOBJ1D(CharCanvas *, u8 *, int, int, int);
void NNSi_G2dTextCanvasDrawText(TextCanvas *, int, int, int, int, const char *, Direction);
}
extern "C" void DrawSpriteLabel_021f17e0(u8 *scene, int index,
                                                   u8 *sprite, const char *text,
                                                   int color) {
  int tile = GetSpriteTileNumber(sprite + 0xc8);
  u8 *slot = scene + index * 40;
  CharCanvas chars;
  NNS_G2dCharCanvasInitForOBJ1D(&chars, *(u8 **)(slot + 0x25f4), 8, 2, 4);
  chars.methods->clear(&chars, 0);
  TextCanvas canvas;
  SetRect_0203734c(&canvas, &chars, target_021a0a38, 0, 1);
  NNSi_G2dTextCanvasDrawText(&canvas, 32, 9, color, 0x212, text,
                  NNSi_G2dGetTextDirection(canvas.font));
  CopyTilesWithDefault(scene + 0x25f0 + index * 40, *(short *)(sprite + 0x16c),
                  tile << 7);
}
