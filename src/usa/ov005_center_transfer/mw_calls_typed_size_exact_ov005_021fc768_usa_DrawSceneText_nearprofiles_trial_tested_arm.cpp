/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawCenteredBoardText ov005_021fc768_usa_DrawSceneText_v0
#define HandleTextColorModeTag target_0200b8a0
#define NNSi_G2dGetTextDirection target_02037360
#define NNSi_G2dTextCanvasDrawTaggedText target_0208b9cc
#define QueueCanvasToVram target_01ff87cc
#define MeasureCanvasText target_021f7e90
/* NAMES END */
#include "wwdiy/center_exchange.h"
struct Direction {signed char x, y;};
struct TextExtent {int width, height;};
extern "C" {
extern unsigned char HandleTextColorModeTag[];
Direction NNSi_G2dGetTextDirection(const void *);
void NNSi_G2dTextCanvasDrawTaggedText(SceneTextCanvas *, int x, int y, int color, const char *, unsigned char *, void *, Direction);
void QueueCanvasToVram(CanvasSurface *, int, int);
void MeasureCanvasText(TextExtent *, SceneTextCanvas *, const char *);
}
#define CANVAS_METHODS(canvas) ((const MenuCharCanvasMethods *)(canvas).methods)

/* Clears the page's text layer and draws `text` (0 for none) in its middle. */
extern "C" void DrawCenteredBoardText(CenterScene *scene, const char *text) {
  CANVAS_METHODS(scene->text28BD8.charCanvas)->clear(&scene->text28BD8.charCanvas, 0);
  if (text) {
    TextExtent size;
    MeasureCanvasText(&size, &scene->text28BD8.textCanvas, text);
    int x, y;
    y = 84 - size.height / 2;
    x = (256 - size.width) / 2;
    NNSi_G2dTextCanvasDrawTaggedText(&scene->text28BD8.textCanvas, x, y, 1, text, HandleTextColorModeTag, 0,
                                     NNSi_G2dGetTextDirection(scene->text28BD8.textCanvas.font));
  }
  QueueCanvasToVram(&scene->text28BD8.image, 22, 32);
}
