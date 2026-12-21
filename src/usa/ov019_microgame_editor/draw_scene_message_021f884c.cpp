typedef unsigned char u8;
#include "generated/prompt_char_canvas.h"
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
extern u8 HandleHelpTextColorTag[], gMessageBank[];
const char *GetMessageString(u8 *, int);
void NNSi_G2dTextCanvasDrawTaggedText(TextCanvas *, int, int, int, const char *, u8 *, void *,
                     Direction);
}

/* Main-screen BG 3 (wwdiy/canvas.h flags). */
#define MESSAGE_VRAM (GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 3)
#define MESSAGE_VRAM_OFFSET 0x4620

/* Draws message `id` into images2848[0] (a cleared 24 x 6 tile canvas) at
 * y 5, or y 4 when `raised` is set, and copies it to main-screen BG 3 at
 * 0x4620. */
extern "C" void DrawSceneMessage_021f884c(MicrogameEditor *editor, int id,
                                          int raised) {
  Message msg;
  CharCanvas chars;
  TextCanvas canvas;
  InitTextStringBuffer(&msg);
  InitCanvasSurface(editor->images2848[0], 24, 6);
  FillCanvas(editor->images2848[0], 0);
  NNS_G2dCharCanvasInitForBG(&chars, ((CanvasSurface *)editor->images2848[0])->pixels, 24, 6, 4);
  NNS_G2dTextCanvasInit(&canvas, &chars, gFont, 0, 2);
  int y = 5;
  if (raised)
    --y;
  const char *text = GetMessageString(gMessageBank, id);
  NNSi_G2dTextCanvasDrawTaggedText(&canvas, 0, y, 2, text, HandleHelpTextColorTag, 0,
                  NNSi_G2dGetTextDirection(canvas.font));
  QueueCanvasToVram(editor->images2848[0], MESSAGE_VRAM, MESSAGE_VRAM_OFFSET);
  FreeTextStringBuffer(&msg);
}
