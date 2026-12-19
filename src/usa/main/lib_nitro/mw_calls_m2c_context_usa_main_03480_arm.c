/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NNS_G2dCharCanvasInitForBG main_0208b098_usa_context
#define InitCharCanvas target_0208af4c
#define gG2dCanvasDrawForBG target_020ba948
/* NAMES END */
#include "wwdiy/nitro_libs.h"

extern void InitCharCanvas();
extern const u32 gG2dCanvasDrawForBG[]; /* the draw and clear functions of this layout */

/* Sets up text drawing into the tiles of a background. `width` is also the
 * number of tiles from one row to the next. */
void NNS_G2dCharCanvasInitForBG(void *canvas, void *tiles, int width, int height, int colorMode) {
    InitCharCanvas(canvas, tiles, width, height, colorMode, gG2dCanvasDrawForBG, width);
}
