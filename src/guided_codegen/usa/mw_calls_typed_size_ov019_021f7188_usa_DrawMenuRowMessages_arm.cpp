/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawMenuRowMessages_021f7188 ov019_021f7188_usa_DrawMenuRowMessages
#define ProcessScriptOperandWidth target_0200b9d8
#define IsEditorModeAvailable target_02206698
#define DrawRuleParameterText target_021f668c
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ConstructImageBuffer target_01ff81c4
#define InitTextStringBuffer target_0200c034
#define InitCanvasSurface target_01ff82f0
#define FillBufferRange target_01ff8398
#define DrawTextDefaultFont target_0208b098
#define SetRect_0203734c target_0203734c
#define DrawCenteredTaggedText target_0200bea0
#define DrawGlyphWithDefault target_01ff8724
#define FreeTextStringBuffer target_0200c05c
#define DestructImageBuffer target_01ff81fc
/* NAMES END */
#include "src/guided_codegen/usa/overlay19_label_canvas.h"
extern "C" {
extern u8 target_021cad24[];
void ProcessScriptOperandWidth(unsigned short, TagCallbackInfo *);
int IsEditorModeAvailable(u8 *);
int DrawRuleParameterText(u8 *, int, u8 *, TextCanvas *, int, int, int, const char *,
                    const char *);
}
extern "C" void DrawMenuRowMessages_021f7188(u8 *scene) {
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

    const char *text = GetMessageString(gMessageBank, 0x1401a5);
    int y = i * 20 + 3;
    if (!DrawRuleParameterText(scene, 1, data + 0x2a30 + 6 * i, &canvas, 140, y, 1,
                         text, text)) {
      int id = IsEditorModeAvailable(scene) ? 0x1401a6 : 0x1401aa;
      const char *fallbackText = GetMessageString(gMessageBank, id);
      DrawCenteredTaggedText(&canvas, 140, y, 2, fallbackText, ProcessScriptOperandWidth, 0);
    }
  }
  DrawGlyphWithDefault(&surface, 23, 32);
  FreeTextStringBuffer(&message);
  DestructImageBuffer(&surface);
}
