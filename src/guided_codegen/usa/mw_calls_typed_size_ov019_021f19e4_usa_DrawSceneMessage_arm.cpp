/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawSceneMessage_021f19e4 ov019_021f19e4_usa_DrawSceneMessage
#define CopyTilesWithDefault target_01ff87cc
#define NNSi_G2dGetTextDirection target_02037360
#define SetRect_0203734c target_0203734c
#define InitTextStringBuffer target_0200c034
#define FreeTextStringBuffer target_0200c05c
#define BuildTextPrefix target_0200c184
#define InitCanvasSurface target_01ff82f0
#define FillBufferRange target_01ff8398
#define DrawTextDefaultFont target_0208b098
#define MeasureMessageGlyph target_0200b7d4
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define NNSi_G2dTextCanvasDrawTaggedText target_0208b9cc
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

extern "C" void DrawSceneMessage_021f19e4(u8 *scene, int count) {
  Message msg;
  CharCanvas chars;
  TextCanvas canvas;
  InitTextStringBuffer(&msg);
  InitCanvasSurface(scene + 10352, 26, 3);
  FillBufferRange(scene + 10352, 1);
  DrawTextDefaultFont(&chars, *(u8 **)(scene + 10356), 26, 3, 4);
  SetRect_0203734c(&canvas, &chars, target_021a0a38, 0, 0);
  if (count >= 1) {
    BuildTextPrefix(
        &msg,
        GetMessageString(gMessageBank, 0x150032 + *(int *)(scene + 0x2b75c)),
        count);
    const char *text = msg.text;
    NNSi_G2dTextCanvasDrawTaggedText(&canvas, 2, 1, 2, text, MeasureMessageGlyph, 0,
                    NNSi_G2dGetTextDirection(canvas.font));
  }
  CopyTilesWithDefault(scene + 10352, 39, 12320);
  FreeTextStringBuffer(&msg);
}
