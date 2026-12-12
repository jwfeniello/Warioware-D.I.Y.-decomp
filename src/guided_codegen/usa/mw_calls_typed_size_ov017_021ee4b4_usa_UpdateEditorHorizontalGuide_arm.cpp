/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearCanvasSweepRow ov017_021ee4b4_usa_UpdateEditorHorizontalGuide
#define SetControlVisibility target_0200ea20
#define gGraphicsEditFrame target_021a2c88
#define gNoCallback target_020bfc00
#define GetCanvasClearColor target_021f5de8
#define DrawCanvasLine target_0201321c
#define ApplyGraphicsSelection target_021f1dd4
#define FinishGraphicsToolStep_021f4ea4 target_021f4ea4
/* NAMES END */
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
