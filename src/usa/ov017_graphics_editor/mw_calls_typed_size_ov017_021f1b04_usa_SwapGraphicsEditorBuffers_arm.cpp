/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SwapGraphicsEditorBuffers ov017_021f1b04_usa_SwapGraphicsEditorBuffers
#define CopyCanvasLayerBuffer target_02012c1c
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" void CopyCanvasLayerBuffer(GraphicsCanvas *destination, GraphicsCanvas *source);

#define CANVAS_AT(frame, buffer) ((GraphicsCanvas *)((frame) + (buffer) * sizeof(GraphicsCanvas)))

/* The undo snapshot taken when a lifted selection is changed: for every
 * frame, copies the current surface into the other buffer and the current
 * surface back from framesWithoutSelection (probably the frame without the selection),
 * then switches canvasBuffer, so undo returns to that state. Marks the
 * snapshot as saved (undoSaved) and clears selectionLifted. */
extern "C" void SwapGraphicsEditorBuffers(GraphicsEditor *editor) {
  editor->undoSaved = 1;
  for (int i = 0; i < GRAPHICS_CANVAS_FRAMES; ++i) {
    int index = editor->canvasBuffer;
    /* canvas[i] by byte address: &editor->canvas[i][index] compiles with
     * other registers. */
    u8 *frame = (u8 *)editor->canvas + i * sizeof(editor->canvas[0]);
    CopyCanvasLayerBuffer(CANVAS_AT(frame, !index), CANVAS_AT(frame, index));
    CopyCanvasLayerBuffer(CANVAS_AT(frame, editor->canvasBuffer), &editor->framesWithoutSelection[i]);
  }
  editor->canvasBuffer = !editor->canvasBuffer;
  editor->selectionLifted = 0;
}
