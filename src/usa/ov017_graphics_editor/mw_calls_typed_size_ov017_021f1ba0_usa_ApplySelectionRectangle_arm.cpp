/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearGraphicsSelection ov017_021f1ba0_usa_ApplySelectionRectangle
#define InitCanvasFilledRectangle target_02013ba0
#define gMessageBank target_021a2760
#define gGraphicsEditFrame target_021a2c88
#define gPaintScreenCallbacks target_02202600
#define GetCanvasClearColor target_021f5de8
#define GetMessageString target_0200c3cc
#define SaveCanvasUndoSnapshot target_021f1a80
#define CopyCanvasLayerBuffer target_02012c1c
#define SetPromptTextImmediate target_02039814
/* NAMES END */
#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

/* Entry 108 of the callback table: ApplyCanvasToolStep_LineFill. */
#define CALLBACK_LINE_FILL_STEP 108

extern "C" {
extern u8 gMessageBank[];
extern int gGraphicsEditFrame; /* frame being edited */
extern MemberCallbackRecord gPaintScreenCallbacks[]; /* the callback table */
int GetCanvasClearColor(GraphicsEditor *);
u8 *GetMessageString(u8 *, int);
void SaveCanvasUndoSnapshot(GraphicsEditor *),
    CopyCanvasLayerBuffer(GraphicsCanvas *destination, GraphicsCanvas *source),
    InitCanvasFilledRectangle(GraphicsCanvas *, int, int, int, int, int),
    SetPromptTextImmediate(GraphicsEditor *, u8 *);
}

/* While a selection is made (tool step 5): puts every frame back as it was
 * before the selection was lifted (framesWithoutSelection), saves an undo snapshot,
 * and starts an animated fill of the selection rectangle with the blank
 * colour (InitCanvasFilledRectangle sets it up, ApplyCanvasToolStep_LineFill
 * runs it as the scene's per-frame callback). Probably deletes the
 * selection. Turns the selection option buttons on and buttons[6]-[10]
 * off, goes to tool step 7 and shows prompt 0xF0068. */
extern "C" void ClearGraphicsSelection(GraphicsEditor *editor) {
  if (editor->toolStep == GRAPHICS_STEP_SELECTION_MADE) {
    for (int i = 0; i < GRAPHICS_CANVAS_FRAMES; i++)
      CopyCanvasLayerBuffer(&editor->canvas[i][editor->canvasBuffer], &editor->framesWithoutSelection[i]);
    SaveCanvasUndoSnapshot(editor);
    editor->effectRunning = 1;
    InitCanvasFilledRectangle(&editor->canvas[gGraphicsEditFrame][editor->canvasBuffer],
                           editor->rectX0, editor->rectY0, editor->rectX1, editor->rectY1,
                           GetCanvasClearColor(editor));
    MemberCallbackRecord cb = gPaintScreenCallbacks[CALLBACK_LINE_FILL_STEP];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)&editor->updateCallback = cb;
    editor->selectionOptionButtons[0].widget.active = 1;
    editor->selectionOptionButtons[1].widget.active = 1;
    editor->buttons[6].active = 0;
    editor->buttons[7].active = 0;
    editor->buttons[8].active = 0;
    editor->buttons[9].active = 0;
    editor->buttons[10].active = 0;
    editor->toolStep = GRAPHICS_STEP_SELECTION_DONE;
    SetPromptTextImmediate(editor, GetMessageString(gMessageBank, 0xf0068));
  }
}
