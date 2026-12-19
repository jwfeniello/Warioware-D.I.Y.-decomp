/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplyGraphicsSelection ov017_021f1dd4_usa_ApplyGraphicsSelection
#define RestoreGraphicsSelectionLayers target_021f1f6c
#define SwapGraphicsEditorBuffers target_021f1b04
#define gMessageBank target_021a2760
#define gGraphicsEditFrame target_021a2c88
#define GetMessageString target_0200c3cc
#define ShowBarTextThenDefault target_02039814
#define ShowDefaultButtonHint target_02037cb4
#define UpdateUndoButton target_021f3434
#define BlitCanvasBrush target_0201308c
#define SetSlideInFromRight target_0200f5e0
#define PlaySoundEffect target_02005ba4
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

#define TOOL_SELECTION 8 /* toolButtons[8]: the selection tool */

extern "C" {
extern u8 gMessageBank[];
extern int gGraphicsEditFrame; /* frame being edited */
u8 *GetMessageString(u8 *, int);
void ShowBarTextThenDefault(GraphicsEditor *, u8 *), ShowDefaultButtonHint(GraphicsEditor *, GraphicsButton *, int),
    UpdateUndoButton(GraphicsEditor *), RestoreGraphicsSelectionLayers(GraphicsEditor *),
    SwapGraphicsEditorBuffers(GraphicsEditor *), BlitCanvasBrush(GraphicsCanvas *, int, int),
    SetSlideInFromRight(GraphicsWidget *, int), PlaySoundEffect(GraphicsSound *, int);
}
/* The smaller of two coordinates. */
static inline int minCoordinate(int a, int b) { return a <= b ? a : b; }

/* Ends a lifted selection (tool step 5). If nothing was cut out yet
 * (selectionLifted clear) only puts the frames back (RestoreGraphicsSelectionLayers).
 * Otherwise takes the undo snapshot of SwapGraphicsEditorBuffers and draws
 * the held image (the canvas brush, probably) into the current frame,
 * centred on the rectangle moved by selectionMoveX/Y; shows prompt 0xF0067
 * and the selection tool's prompt, turns the selection option buttons on
 * and buttons[6]-[10] off, moves buttons[25] to x 32 and turns it on, goes
 * to step 7 and plays sound 8. */
extern "C" void ApplyGraphicsSelection(GraphicsEditor *editor) {
  if (editor->toolStep != GRAPHICS_STEP_SELECTION_MADE)
    return;
  if (!editor->selectionLifted) {
    RestoreGraphicsSelectionLayers(editor);
    return;
  }
  editor->canvasChanged = 1;
  SwapGraphicsEditorBuffers(editor);
  BlitCanvasBrush(
      &editor->canvas[gGraphicsEditFrame][editor->canvasBuffer],
      editor->selectionMoveX + minCoordinate(editor->rectX0, editor->rectX1) +
          ((unsigned)editor->selectionWidth >> 1),
      editor->selectionMoveY + minCoordinate(editor->rectY0, editor->rectY1) +
          ((unsigned)editor->selectionHeight >> 1));
  ShowBarTextThenDefault(editor, GetMessageString(gMessageBank, 0xf0067));
  ShowDefaultButtonHint(editor, &editor->toolButtons[TOOL_SELECTION], 0);
  UpdateUndoButton(editor);
  editor->selectionOptionButtons[0].widget.active = 1;
  editor->selectionOptionButtons[1].widget.active = 1;
  editor->buttons[6].active = 0;
  editor->buttons[7].active = 0;
  editor->buttons[8].active = 0;
  editor->buttons[9].active = 0;
  editor->buttons[10].active = 0;
  SetSlideInFromRight(&editor->buttons[25], 32);
  editor->buttons[25].active = 1;
  editor->toolStep = GRAPHICS_STEP_SELECTION_DONE;
  PlaySoundEffect(&editor->soundEffects, 8);
}
