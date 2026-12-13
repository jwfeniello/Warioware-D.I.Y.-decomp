/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckGraphicsSelectionBytes ov017_021f58e4_usa_CheckGraphicsSelectionBytes
#define gGraphicsEditFrame target_021a2c88
/* NAMES END */

typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" int gGraphicsEditFrame; /* frame being edited */

/* Returns 1 when no byte of the current frame's surface is 0, else 0. */
extern "C" int CheckGraphicsSelectionBytes(GraphicsEditor *editor) {
  /* canvas[frame][canvasBuffer] as an offset from the editor, read through
   * canvas[0][0]: indexing the array directly compiles differently. */
  GraphicsEditor *shifted = (GraphicsEditor *)((u8 *)editor + gGraphicsEditFrame * sizeof(editor->canvas[0])
                                               + editor->canvasBuffer * sizeof(GraphicsCanvas));
  u8 *p = shifted->canvas[0][0].surface.pixels;
  unsigned n = shifted->canvas[0][0].surface.size;
  for (unsigned i = 0; i < n; ++i, ++p) {
    if (!*p)
      return 0;
  }
  return 1;
}
