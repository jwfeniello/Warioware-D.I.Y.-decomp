/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawEditorExampleCaption ov019_021f19e4_usa_DrawSceneMessage
#define InitTextStringBuffer target_0200c034
#define gFont target_021a0a38
#define NNSi_G2dGetTextDirection target_02037360
#define NNS_G2dTextCanvasInit target_0203734c
#define QueueCanvasToVram target_01ff87cc
#define FreeTextStringBuffer target_0200c05c
#define BuildTextPrefix target_0200c184
#define InitCanvasSurface target_01ff82f0
#define FillCanvas target_01ff8398
#define NNS_G2dCharCanvasInitForBG target_0208b098
#define MeasureMessageGlyph target_0200b7d4
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define NNSi_G2dTextCanvasDrawTaggedText target_0208b9cc
/* NAMES END */
typedef unsigned char u8;
#include "src/guided_codegen/usa/prompt_char_canvas.h"
#include "wwdiy/microgame_editor.h"
struct Direction {
  signed char x, y;
};
extern "C" {
extern u8 gFont[];  /* probably the font */
Direction NNSi_G2dGetTextDirection(void *);
void NNS_G2dTextCanvasInit(TextCanvas *, CharCanvas *, void *, int, int);
void QueueCanvasToVram(u8 *, int, int);
}
/* A text string buffer (InitTextStringBuffer); text is the built string. */
struct Message {
  unsigned state;
  const char *text;
  u8 buffer[68];
};
extern "C" {
void InitTextStringBuffer(Message *), FreeTextStringBuffer(Message *),
    BuildTextPrefix(Message *, const char *, int);
void InitCanvasSurface(u8 *, int, int), FillCanvas(u8 *, int);
void NNS_G2dCharCanvasInitForBG(CharCanvas *, u8 *, int, int, int);
extern u8 MeasureMessageGlyph[], gMessageBank[];
const char *GetMessageString(u8 *, int);
void NNSi_G2dTextCanvasDrawTaggedText(TextCanvas *, int, int, int, const char *, u8 *, void *,
                     Direction);
}

/* The example captions: message EXAMPLE_CAPTIONS + example. */
#define EXAMPLE_CAPTIONS 0x150032
/* VRAM target of the caption: sub-engine BG 3 (wwdiy/canvas.h flags). */
#define CAPTION_VRAM (GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 3)
#define CAPTION_VRAM_OFFSET 0x3020

/* Draws the first `count` characters of the caption of the example being
 * shown (message 0x150032 + example) into images2848[1], a cleared
 * 26 x 3 tile canvas, and copies it to sub-screen BG 3 at 0x3020. With a
 * count below 1 the caption is cleared. */
extern "C" void DrawEditorExampleCaption(MicrogameEditor *editor, int count) {
  Message msg;
  CharCanvas chars;
  TextCanvas canvas;
  InitTextStringBuffer(&msg);
  InitCanvasSurface(editor->images2848[1], 26, 3);
  FillCanvas(editor->images2848[1], 1);
  NNS_G2dCharCanvasInitForBG(&chars, ((CanvasSurface *)editor->images2848[1])->pixels, 26, 3, 4);
  NNS_G2dTextCanvasInit(&canvas, &chars, gFont, 0, 0);
  if (count >= 1) {
    BuildTextPrefix(
        &msg,
        GetMessageString(gMessageBank, EXAMPLE_CAPTIONS + editor->example),
        count);
    const char *text = msg.text;
    NNSi_G2dTextCanvasDrawTaggedText(&canvas, 2, 1, 2, text, MeasureMessageGlyph, 0,
                    NNSi_G2dGetTextDirection(canvas.font));
  }
  QueueCanvasToVram(editor->images2848[1], CAPTION_VRAM, CAPTION_VRAM_OFFSET);
  FreeTextStringBuffer(&msg);
}
