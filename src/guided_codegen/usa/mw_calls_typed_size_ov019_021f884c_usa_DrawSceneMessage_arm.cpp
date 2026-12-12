/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawSceneMessage_021f884c ov019_021f884c_usa_DrawSceneMessage
#define CopyTilesWithDefault target_01ff87cc
#define NNSi_G2dGetTextDirection target_02037360
#define SetRect_0203734c target_0203734c
#define InitTextStringBuffer target_0200c034
#define FreeTextStringBuffer target_0200c05c
#define InitCanvasSurface target_01ff82f0
#define FillBufferRange target_01ff8398
#define DrawTextDefaultFont target_0208b098
#define MeasureMessageGlyph target_0200b7d4
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define NNSi_G2dTextCanvasDrawTaggedText target_0208b9cc
#define BuildTextPrefix target_0200c184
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
struct Message {
  unsigned state;
  const char *text;
  u8 buffer[68];
};
extern "C" {
void InitTextStringBuffer(Message *), FreeTextStringBuffer(Message *),
    BuildTextPrefix(Message *, const char *, int);
void InitCanvasSurface(u8 *, int, int), FillBufferRange(u8 *, int),
    CopyTilesWithDefault(u8 *, int, int);
void DrawTextDefaultFont(CharCanvas *, u8 *, int, int, int);
extern u8 MeasureMessageGlyph[], gMessageBank[];
const char *GetMessageString(u8 *, int);
void NNSi_G2dTextCanvasDrawTaggedText(TextCanvas *, int, int, int, const char *, u8 *, void *,
                     Direction);
}

extern "C" void DrawSceneMessage_021f884c(u8 *scene, int id,
                                                    int raised) {
  Message msg;
  CharCanvas chars;
  TextCanvas canvas;
  InitTextStringBuffer(&msg);
  InitCanvasSurface(scene + 10312, 24, 6);
  FillBufferRange(scene + 10312, 0);
  DrawTextDefaultFont(&chars, *(u8 **)(scene + 10316), 24, 6, 4);
  SetRect_0203734c(&canvas, &chars, target_021a0a38, 0, 2);
  int y = 5;
  if (raised)
    --y;
  const char *text = GetMessageString(gMessageBank, id);
  NNSi_G2dTextCanvasDrawTaggedText(&canvas, 0, y, 2, text, MeasureMessageGlyph, 0,
                  NNSi_G2dGetTextDirection(canvas.font));
  CopyTilesWithDefault(scene + 10312, 23, 17952);
  FreeTextStringBuffer(&msg);
}
