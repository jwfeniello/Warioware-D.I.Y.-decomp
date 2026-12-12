/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClampToImageX ov017_021f5d68_usa_ClampGraphicsSelectionX
#define ClampInt_021e4664 target_021e4664
/* NAMES END */

typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" void ClampInt_021e4664(int *, int, int);

/* Clamps a canvas x to the columns of the image, which is centred in the
 * canvas surface. */
extern "C" int ClampToImageX(GraphicsEditor *editor,
                                                          int x) {
  int total = editor->canvasWidth;
  int margin = (total - editor->imageWidth) / 2;
  ClampInt_021e4664(&x, margin, total - margin - 1);
  return x;
}
