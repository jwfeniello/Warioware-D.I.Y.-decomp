#include "generated/ov017_graphics_tool.h"
#include "wwdiy/graphics_editor.h"

/* ov017_graphics_tool.h declares the tool helpers with u8 * parameters,
 * hence the casts at their calls. */
extern "C" {
extern int gGraphicsEditFrame; /* frame being edited */
void FillCanvas(GraphicsCanvas *, int), UpdateUndoButton(GraphicsEditor *);
int GetCanvasClearColor(GraphicsEditor *); /* the blank colour of the canvas */
}

/* Press handler of the plain canvas clear (the first of the clear effects,
 * 021e9b2c-021e9f88): unless a tool step is still running, resets the sound
 * heap and loads sound 6 (probably the effect's sound group), animates the
 * button and, unless IsGraphicsEditLocked refuses, finishes the
 * tool step, saves an undo snapshot and fills the current frame with the
 * blank colour. */
extern "C" void ClearGraphicsCanvas(GraphicsEditor *editor,
                                                           GraphicsWidget *button) {
  if (!FinishGraphicsToolStep_021f4ea4((u8 *)editor)) {
    /* Read through a u8 ** cast: audio->data compiles differently. */
    u8 *audio = (u8 *)&target_0219f040;
    NNS_SndHeapLoadState(*(u8 **)audio, 2);
    NNS_SndArcLoadGroup(6, *(u8 **)audio);
    ShowButtonStateAndPlaySound((u8 *)editor, (u8 *)button, 0, 1, 0);
    if (!IsGraphicsEditLocked((u8 *)editor)) {
      ShowTimedButtonHint((u8 *)editor, (u8 *)button, 0, 0);
      ApplyGraphicsSelection((u8 *)editor);
      FinishGraphicsToolStep_021f4ea4((u8 *)editor);
      editor->toolStep = 0;
      SaveCanvasUndoSnapshot((u8 *)editor);
      FillCanvas(&editor->canvas[gGraphicsEditFrame][editor->canvasBuffer],
                      GetCanvasClearColor(editor));
      UpdateUndoButton(editor);
    }
  }
}
