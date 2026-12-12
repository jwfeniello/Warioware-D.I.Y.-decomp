/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawMenuRowMessages_021f6a54 ov019_021f6a54_usa_DrawMenuRowMessages
#define ProcessScriptOperandWidth target_0200b9d8
#define IsEditorFeatureUnlocked target_022063dc
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define DrawCommandDescription target_021f4abc
#define DrawCenteredTaggedText target_0200bea0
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
extern "C" {
extern u8 target_021cad24[];
void ProcessScriptOperandWidth(unsigned short, TagCallbackInfo *);
int IsEditorFeatureUnlocked(u8 *);
int DrawCommandDescription(u8 *, int, u8 *, int, TextCanvas *, LabelSurface *, int,
                    int, int, const char *);
int target_021f3fd4(u8 *, int, u8 *, TextCanvas *, LabelSurface *, int, int,
                    int, const char *, const char *);
}
extern "C" void DrawMenuRowMessages_021f6a54(u8 *scene) {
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
  for (int i = 0; i < 6; ++i) {
    u8 *data = *(u8 **)(target_021cad24 + 0xb2c) + 0xbb89;
    data += 720 * *(int *)(scene + 0x2b768);
    data += 120 * i;
    const char *text = GetMessageString(gMessageBank, 0x1401a5);
    int y = i * 20 + 3;
    if (i == 0) {
      if (!DrawCommandDescription(scene, 1, data + 48, i, &canvas, &surface, 122, y, 1,
                           text)) {
        int id = IsEditorFeatureUnlocked(scene) ? 0x1401a6 : 0x1401aa;
        const char *fallbackText = GetMessageString(gMessageBank, id);
        DrawCenteredTaggedText(&canvas, 122, y, 2, fallbackText, ProcessScriptOperandWidth, 0);
      }
    } else {
      if (!target_021f3fd4(scene, 1, data, &canvas, &surface, 122, y, 1, text,
                           text)) {
        int id = IsEditorFeatureUnlocked(scene) ? 0x1401a6 : 0x1401aa;
        const char *fallbackText = GetMessageString(gMessageBank, id);
        DrawCenteredTaggedText(&canvas, 122, y, 2, fallbackText, ProcessScriptOperandWidth, 0);
      }
    }
  }
  DrawGlyphWithDefault(&surface, 23, 32);
  FreeTextStringBuffer(&message);
  DestructImageBuffer(&surface);
}
