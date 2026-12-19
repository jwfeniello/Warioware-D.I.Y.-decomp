/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawGraphicsEditorHintText ov017_021eed38_usa_DrawGraphicsEditorHintText
#define gPaintScreenCallbacks target_02202600
#define strcpy target_020ab428
#define NNS_G2dCharCanvasInitForBG target_0208b098
#define NNSi_G2dTextCanvasDrawText target_0208b7c8
#define GetUtf8SequenceLength target_020011ec
#define NNSi_G2dFontGetTextWidth target_0208a1cc
#define G2_GetBG1CharPtr target_02091228
#define MemClear target_020b68d0
/* NAMES END */
#include "generated/member_callback.h"
#include "generated/text_direction.h"
#include "wwdiy/graphics_editor.h"

/* Entry 115 of the callback table: UpdateZoomIndicatorScale. */
#define CALLBACK_HINT_ICON 115

extern "C" {
extern MemberCallbackRecord gPaintScreenCallbacks[];
void strcpy(char *, const char *),
    NNS_G2dCharCanvasInitForBG(CharCanvas *, u8 *, int, int, int),
    NNSi_G2dTextCanvasDrawText(TextCanvas *, int, int, int, int, const char *, Direction);
int GetUtf8SequenceLength(const char *), NNSi_G2dFontGetTextWidth(void *, int, const char *);
u8 *G2_GetBG1CharPtr();
}
/* Read from the hint text widget's motion (+0x24): the short at its +0x14
 * (widget +0x38) is compared with hintTextX as the width of the text. */
struct TextPanel {
  u8 padding[20];
  short width;
};

/* callbackA4 of the hint text widget (set by SelectGraphicsEditorHint):
 * draws hintText on BG1 with fonts[1] one character at a time, at
 * hintTextX in the direction of the font's glyph flags, advancing
 * hintTextX by each character's width and counting the characters in the
 * widget's id. Returns once the text reaches the panel width, leaving the
 * rest in hintText. At the end of the text, restarts the hint icon's timer
 * and makes UpdateZoomIndicatorScale its per-frame callback. */
extern "C" void DrawGraphicsEditorHintText(GraphicsEditor *editor, GraphicsWidget *widget) {
  if (editor->hintText) {
    TextPanel *panel = (TextPanel *)editor->fontWidgets[FONT_HINT_TEXT].motion;
    do {
      char text[256];
      strcpy(text, editor->hintText);
      int length = GetUtf8SequenceLength(text);
      text[length] = 0;
      editor->hintText += length;
      CharCanvas characters;
      NNS_G2dCharCanvasInitForBG(&characters, G2_GetBG1CharPtr() + 0x6000, 22, 2, 4);
      TextCanvas canvas;
      canvas.characters = &characters;
      canvas.font = &editor->fonts[1];
      canvas.horizontalSpacing = 1;
      canvas.verticalSpacing = 1;
      int pos = editor->hintTextX;
      Direction dir;
      void *font = canvas.font;
      MemClear(&dir, sizeof(dir));
      switch (static_cast<const CanvasFont *>(font)->info->glyph->flags) {
      case 0:
      case 7:
        dir.x = 1;
        break;
      case 1:
      case 2:
        dir.y = 1;
        break;
      case 3:
      case 4:
        dir.x = -1;
        break;
      case 5:
      case 6:
        dir.y = -1;
        break;
      }

      NNSi_G2dTextCanvasDrawText(&canvas, pos, 0, 1, 9, text, dir);
      editor->hintTextX +=
          NNSi_G2dFontGetTextWidth(canvas.font, canvas.horizontalSpacing, text);
      widget->id++;
      if (editor->hintTextX >= panel->width)
        return;
      if (!text[0]) {
        editor->fontWidgets[FONT_HINT_ICON].timer = 0;
        MemberCallbackRecord cb = gPaintScreenCallbacks[CALLBACK_HINT_ICON];
        cb.encodedThisAdjustment -= 112;
        *(MemberCallbackRecord *)&editor->fontWidgets[FONT_HINT_ICON].updateCallback = cb;
        return;
      }
    } while (true);
  }
}
