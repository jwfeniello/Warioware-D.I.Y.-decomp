/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsGraphicsLayerCovered ov017_021f5854_usa_IsGraphicsLayerCovered
#define gGraphicsEditFrame target_021a2c88
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" int gGraphicsEditFrame; /* frame being edited */

/* Returns 0 if some byte of the current frame's surface is nonzero where
 * the other (undo) buffer's is zero, i.e. the last action drew on a blank
 * spot; else 1. */
extern "C" int IsGraphicsLayerCovered(GraphicsEditor *editor) {
  int index;
  int frame;
  frame = gGraphicsEditFrame;
  index = editor->canvasBuffer;
  u8 *src = editor->canvas[frame][index].surface.pixels;
  u8 *other = editor->canvas[frame][(index == 0 ? 1 : 0)].surface.pixels;
  unsigned count = editor->canvas[frame][index].surface.size;
  for (unsigned i = 0; i < count; ++i, ++other, ++src) {
    if (*other == 0 && *src != 0)
      return 0;
  }
  return 1;
}
