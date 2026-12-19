/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FlipSelectionBufferHorizontally ov017_021f1474_usa_FlipEditorSelectionHorizontally_v0
#define MIi_CpuCopy32 target_02095540
#define AllocWithFlags target_02002730
#define FreeHeapLocked target_0200274c
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
u8 *AllocWithFlags(int size, int flags);
void MIi_CpuCopy32(const void *source, void *destination, unsigned size);
void FreeHeapLocked(void *block);
}

/* Mirrors the held image (selectionPixels, selectionWidth x
 * selectionHeight, one byte per pixel) left to right through a temporary
 * heap buffer. */
extern "C" void FlipSelectionBufferHorizontally(GraphicsEditor *editor) {
  int rounded;
  u8 *flipped;
  int height;
  int width;
  height = editor->selectionHeight;
  width = editor->selectionWidth;
  int y;
  int x;
  u8 *row;
  int size = width * height;
  rounded = ((size + 3) / 4) * 4; /* MIi_CpuCopy32 copies whole words */
  flipped = AllocWithFlags(size, 0);
  for (y = 0; y < height; ++y) {
    x = 0; /* set before row: for (x = 0; ...) compiles differently */
    row = editor->selectionPixels + y * width;
    for (; x < width; ++x)
      flipped[y * width + width - 1 - x] = row[x];
  }
  MIi_CpuCopy32(flipped, editor->selectionPixels, rounded);
  FreeHeapLocked(flipped);
}
