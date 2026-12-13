/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClampToImageY ov017_021f5da8_usa_ClampGraphicsSelectionY
#define ClampInt_021e4664 target_021e4664
/* NAMES END */

typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" void ClampInt_021e4664(int *, int, int);

/* Clamps a canvas y to the rows of the image (see ClampGraphicsSelectionX). */
extern "C" int ClampToImageY(GraphicsEditor *editor,
                                                          int y) {
  int total = editor->canvasHeight;
  int margin = (total - editor->imageHeight) / 2;
  ClampInt_021e4664(&y, margin, total - margin - 1);
  return y;
}
