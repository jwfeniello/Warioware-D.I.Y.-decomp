typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

class Receiver;
typedef void (Receiver::*Callback)();
extern "C" {
extern int gGraphicsEditFrame; /* frame being edited */
extern Callback gNoCallback; /* the empty callback */
int GetCanvasClearColor(GraphicsEditor *); /* the blank colour of the canvas */
void DrawCanvasLine(GraphicsCanvas *, int, int, int, int, int), ApplyGraphicsSelection(GraphicsEditor *),
    FinishGraphicsToolStep_021f4ea4(GraphicsEditor *), SetControlVisibility(GraphicsWidget *, int);
}

/* Per-frame step of the sweeping canvas clear (the scene's callback, set by
 * ActivateGraphicsTool_021e9c0c): converts the screen y of sweepWidgets[1]
 * to a canvas row and draws a line across the canvas there in the blank
 * colour. Once the row reaches -96 the step ends: the tool step is
 * finished, the widget's per-frame callback cleared and both sweep widgets
 * hidden. */
extern "C" void ClearCanvasSweepRow(GraphicsEditor *editor) {
  short row = editor->sweepWidgets[1].y - (96 - editor->canvasHeight / 2);
  int blank = GetCanvasClearColor(editor);
  DrawCanvasLine(&editor->canvas[gGraphicsEditFrame][editor->canvasBuffer],
                  0, row, 192, row, blank);
  if (row <= -96) {
    ApplyGraphicsSelection(editor);
    FinishGraphicsToolStep_021f4ea4(editor);
    editor->toolStep = 0;
    *(Callback *)&editor->sweepWidgets[1].updateCallback = gNoCallback;
    SetControlVisibility(&editor->sweepWidgets[0], 0);
    SetControlVisibility(&editor->sweepWidgets[1], 0);
  }
}
