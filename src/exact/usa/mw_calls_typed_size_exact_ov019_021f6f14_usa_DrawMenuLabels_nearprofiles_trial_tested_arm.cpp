/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawMenuLabels_021f6f14 ov019_021f6f14_usa_DrawMenuLabels_v0
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define DrawCenteredTaggedText target_0200bea0
#define SkipTextControlCode target_0200ba60
#define ConstructImageBuffer target_01ff81c4
#define InitTextStringBuffer target_0200c034
#define InitCanvasSurface target_01ff82f0
#define FillBufferRange target_01ff8398
#define DrawTextDefaultFont target_0208b098
#define SetRect_0203734c target_0203734c
#define DrawGlyphWithDefault target_01ff8724
#define FreeTextStringBuffer target_0200c05c
#define DestructImageBuffer target_01ff81fc
/* NAMES END */
#include "src/guided_codegen/usa/overlay19_label_canvas.h"
extern "C" const LabelPosition target_0220ce70[];

extern "C" void DrawMenuLabels_021f6f14() {
  LabelMessage message;
  LabelSurface surface;
  CharCanvas chars;
  TextCanvas canvas;
  ConstructImageBuffer(&surface);
  InitTextStringBuffer(&message);
  InitCanvasSurface(&surface, 28, 20);
  FillBufferRange(&surface, 0);
  DrawTextDefaultFont(&chars, surface.pixels, 28, 20, 4);
  SetRect_0203734c(&canvas, &chars, target_021a0a50, 0, 6);
  { int color = 10; const char *text = GetMessageString(gMessageBank, 0x1400a3 + 0); DrawCenteredTaggedText(&canvas, target_0220ce70[0].x - 16, target_0220ce70[0].y - 37, color, text, SkipTextControlCode, 0); }
  { int color = 10; const char *text = GetMessageString(gMessageBank, 0x1400a3 + 1); DrawCenteredTaggedText(&canvas, target_0220ce70[1].x - 16, target_0220ce70[1].y - 37, color, text, SkipTextControlCode, 0); }
  { int color = 10; const char *text = GetMessageString(gMessageBank, 0x1400a3 + 2); DrawCenteredTaggedText(&canvas, target_0220ce70[2].x - 16, target_0220ce70[2].y - 37, color, text, SkipTextControlCode, 0); }
  DrawGlyphWithDefault(&surface, 23, 32);
  FreeTextStringBuffer(&message);
  DestructImageBuffer(&surface);
}
