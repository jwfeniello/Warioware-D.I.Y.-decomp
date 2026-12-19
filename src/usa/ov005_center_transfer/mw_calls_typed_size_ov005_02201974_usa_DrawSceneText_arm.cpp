/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawBoardText ov005_02201974_usa_DrawSceneText
#define HandleTextColorModeTag target_0200b8a0
#define NNSi_G2dGetTextDirection target_02037360
#define NNSi_G2dTextCanvasDrawTaggedText target_0208b9cc
#define MeasureCanvasText target_021f7e90
/* NAMES END */
#include "wwdiy/center_exchange.h"
struct Direction {
  signed char x, y;
};
struct TextExtent {
  int width, height;
};
extern "C" {
extern unsigned char HandleTextColorModeTag[];
Direction NNSi_G2dGetTextDirection(const void *);
void NNSi_G2dTextCanvasDrawTaggedText(SceneTextCanvas *, int x, int y, int color, const char *, unsigned char *, void *,
                     Direction);
TextExtent MeasureCanvasText(SceneTextCanvas *, const char *);
}
/* Where (x, y) is in the text, as NitroSystem's flags. */
#define TEXT_MIDDLE 2
#define TEXT_BOTTOM 4
#define TEXT_TOP 8
#define TEXT_CENTER 16
#define TEXT_RIGHT 32
#define TEXT_LEFT 64

/* Draws `text` on the page's text layer (text28BD8), aligned to (x, y). */
extern "C" void DrawBoardText(CenterScene *scene, const char *text,
                                                 int x, int y, int flags,
                                                 unsigned char color) {
  if (!(flags & TEXT_TOP) || !(flags & TEXT_LEFT)) {
    TextExtent size = MeasureCanvasText(&scene->text28BD8.textCanvas, text);
    if (flags & TEXT_CENTER)
      x -= size.width / 2;
    else if (flags & TEXT_RIGHT)
      x -= size.width;
    if (flags & TEXT_MIDDLE)
      y -= size.height / 2;
    else if (flags & TEXT_BOTTOM)
      y -= size.height;
  }
  NNSi_G2dTextCanvasDrawTaggedText(&scene->text28BD8.textCanvas, x, y, color, text,
                  HandleTextColorModeTag, 0,
                  NNSi_G2dGetTextDirection(scene->text28BD8.textCanvas.font));
}
