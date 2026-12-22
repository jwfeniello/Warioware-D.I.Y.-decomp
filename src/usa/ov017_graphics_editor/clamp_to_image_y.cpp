
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"
#include "wwdiy/decls/ov017_graphics_editor.h"


/* Clamps a canvas y to the rows of the image (see ClampGraphicsSelectionX). */
extern "C" int ClampToImageY(GraphicsEditor *editor,
                                                          int y) {
  int total = editor->canvasHeight;
  int margin = (total - editor->imageHeight) / 2;
  ClampInt_021e4664(&y, margin, total - margin - 1);
  return y;
}
