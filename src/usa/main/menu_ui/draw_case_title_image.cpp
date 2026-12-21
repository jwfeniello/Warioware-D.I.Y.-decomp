#include "wwdiy/menu_ui.h"
#include "generated/text_direction.h"
extern "C" {
/* The text direction per kind (DrawOrientedText). */
extern u8 DrawCaseTitleImage_data_020b8034[];
void NNS_G2dCharCanvasInitForBG(CharCanvas *, u8 *, int, int, int),
    NNS_G2dTextCanvasInit(TextCanvas *, CharCanvas *, void *, int, int),
    DrawOrientedText(TextCanvas *, int, int, int, int, const char *),
    QueueCanvasToVram(CanvasSurface *, int, int);
}

/* BG character the case's title image is queued to. */
#define CASE_TITLE_CHARACTER 0x7800

/* Draws text into the case's title image (width x height characters),
 * filled with colour `fill` first: at (x % 8 + inset, y % 8) in the kind's
 * direction with `flags`, or nothing for no text; then queues the image to
 * the case's layer at CASE_TITLE_CHARACTER. */
extern "C" void DrawCaseTitleImage(CreationCase *box, const char *text,
                                                 int x, int y, int width,
                                                 int height, u8 fill, int inset,
                                                 int flags) {
  CharCanvas chars;
  TextCanvas canvas;
  NNS_G2dCharCanvasInitForBG(&chars, box->titleImage.pixels, width, height, MENU_CHAR_COLORMODE_16);
  NNS_G2dTextCanvasInit(&canvas, &chars, gFont, 0, 1);
  chars.methods->clear(&chars, fill);
  if (text)
    DrawOrientedText(&canvas, x % 8 + inset, y % 8,
                    DrawCaseTitleImage_data_020b8034[box->kind], flags, text);
  QueueCanvasToVram(&box->titleImage, box->layer, CASE_TITLE_CHARACTER);
}
