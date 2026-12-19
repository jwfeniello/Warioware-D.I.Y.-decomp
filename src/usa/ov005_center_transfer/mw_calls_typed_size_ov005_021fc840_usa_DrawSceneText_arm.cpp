/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawCatalogOwner ov005_021fc840_usa_DrawSceneText
#define HandleTextColorModeTag target_0200b8a0
#define NNSi_G2dGetTextDirection target_02037360
#define NNSi_G2dTextCanvasDrawTaggedText target_0208b9cc
#define QueueCanvasToVram target_01ff87cc
/* NAMES END */
#include "wwdiy/center_exchange.h"
struct Direction {
  signed char x, y;
};
extern "C" {
extern unsigned char HandleTextColorModeTag[];
Direction NNSi_G2dGetTextDirection(const void *);
void NNSi_G2dTextCanvasDrawTaggedText(SceneTextCanvas *, int x, int y, int color, const char *, unsigned char *, void *,
                     Direction);
void QueueCanvasToVram(CanvasSurface *, int, int);
}
#define CANVAS_METHODS(canvas) ((const MenuCharCanvasMethods *)(canvas).methods)

/* Draws the name on the tab over the shelf ("X's Catalog"), or clears it when
 * `name` is 0. */
extern "C" void DrawCatalogOwner(CenterScene *scene, const char *name) {
  CANVAS_METHODS(scene->text28C28.charCanvas)->clear(&scene->text28C28.charCanvas, 0);
  if (name)
    NNSi_G2dTextCanvasDrawTaggedText(&scene->text28C28.textCanvas, 11, 4, 1, name,
                    HandleTextColorModeTag, 0,
                    NNSi_G2dGetTextDirection(scene->text28C28.textCanvas.font));
  QueueCanvasToVram(&scene->text28C28.image, 23, 0x7c00);
}
