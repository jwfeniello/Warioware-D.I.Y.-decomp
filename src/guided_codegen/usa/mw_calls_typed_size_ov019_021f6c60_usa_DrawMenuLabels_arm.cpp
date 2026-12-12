/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawMenuLabels_021f6c60 ov019_021f6c60_usa_DrawMenuLabels
#define ConstructImageBuffer target_01ff81c4
#define InitTextStringBuffer target_0200c034
#define InitCanvasSurface target_01ff82f0
#define FillBufferRange target_01ff8398
#define DrawTextDefaultFont target_0208b098
#define SetRect_0203734c target_0203734c
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define DrawCenteredTaggedText target_0200bea0
#define SkipTextControlCode target_0200ba60
#define DrawGlyphWithDefault target_01ff8724
#define FreeTextStringBuffer target_0200c05c
#define DestructImageBuffer target_01ff81fc
/* NAMES END */
#include "src/guided_codegen/usa/overlay19_label_canvas.h"
extern "C" LabelPosition target_0220d0f0[];

extern "C" void DrawMenuLabels_021f6c60(void *scene, int count,
                                                  int firstId,
                                                  const u8 *enabled) {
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
  for (int i = 0; i < count; i++) {
    int color = enabled[i] ? 1 : 10;
    const char *text = GetMessageString(gMessageBank, firstId + i);
    DrawCenteredTaggedText(&canvas, target_0220d0f0[i].x - 17,
                    target_0220d0f0[i].y - 37, color, text, SkipTextControlCode, 0);
  }
  DrawGlyphWithDefault(&surface, 23, 32);
  FreeTextStringBuffer(&message);
  DestructImageBuffer(&surface);
}
