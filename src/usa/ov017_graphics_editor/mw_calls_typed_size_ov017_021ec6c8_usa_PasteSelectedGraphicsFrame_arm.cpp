/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PasteSelectedGraphicsFrame ov017_021ec6c8_usa_PasteSelectedGraphicsFrame
#define gGraphicsEditFrame target_021a2c88
#define gGraphicsEditAnimation target_021a2c8c
#define gSaveManagerHigh target_021cad24
#define gGraphicsEditObject target_021a2bcc
#define gPaintScreenCallbacks target_02202600
#define GetObjectFrameTiles_02031498 target_02031498
#define GetCanvasClearColor target_021f5de8
#define PlaySoundEffect target_02005ba4
#define ShowButtonStateAndPlaySound target_02037bd4
#define StartDisplayFade target_02012198
#define CommitCanvasRectFill target_021f1d0c
#define SaveCanvasUndoSnapshot target_021f1a80
#define WritePackedTileRegion target_01ff8bc4
#define CopyCanvasLayerBuffer target_02012c1c
#define FillCanvasRectangle target_02013a84
#define UpdateUndoButton target_021f3434
/* NAMES END */
#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern GraphicsAppState gSaveManagerHigh;
extern int gGraphicsEditAnimation, gGraphicsEditFrame, gGraphicsEditObject; /* animation, frame, object being edited */
extern MemberCallbackRecord gPaintScreenCallbacks[];
u8 *GetObjectFrameTiles_02031498(u8 *, int, int, int);
int GetCanvasClearColor(GraphicsEditor *); /* the blank colour of the canvas */
void PlaySoundEffect(GraphicsSound *, int), ShowButtonStateAndPlaySound(GraphicsEditor *, GraphicsWidget *, int, int, int),
    StartDisplayFade(void *, int, int, int, int), CommitCanvasRectFill(GraphicsEditor *),
    SaveCanvasUndoSnapshot(GraphicsEditor *), WritePackedTileRegion(GraphicsCanvas *, u8 *),
    CopyCanvasLayerBuffer(GraphicsCanvas *, GraphicsCanvas *), FillCanvasRectangle(GraphicsCanvas *, int, int, int, int, int),
    UpdateUndoButton(GraphicsEditor *);
}

/* Press handler of picker button [33] while a frame is picked: copies the
 * picked frame onto the frame being edited. Refuses (sound 3) for the frame
 * being edited itself. Starts the grid control animation with
 * ResetAndPlayAnimation_021eb940 (entry 73) as its end callback, commits a
 * pending rectangle fill and saves an undo snapshot, then unpacks the
 * picked frame's tiles into the current canvas and copies it to
 * framesWithoutSelection[frame]. A selection made with option 1 of tool 8 (step 5)
 * has its rectangle cleared to the blank colour again. */
extern "C" void PasteSelectedGraphicsFrame(GraphicsEditor *editor,
                                                              GraphicsWidget *button) {
  if (gGraphicsEditAnimation == editor->pickerAnimation &&
      gGraphicsEditFrame == editor->pickerFrame) {
    PlaySoundEffect(&editor->soundEffects, 3);
    return;
  }
  ShowButtonStateAndPlaySound(editor, button, 0, 1, 0);
  StartDisplayFade(editor->gridControl, 2, 16, 16, 1);
  MemberCallbackRecord cb = gPaintScreenCallbacks[73];
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)&editor->gridControlCallback = cb;
  CommitCanvasRectFill(editor);
  SaveCanvasUndoSnapshot(editor);
  if (!(gGraphicsEditAnimation == editor->pickerAnimation &&
        gGraphicsEditFrame == editor->pickerFrame)) {
    WritePackedTileRegion(
        &editor->canvas[gGraphicsEditFrame][editor->canvasBuffer],
        GetObjectFrameTiles_02031498(gSaveManagerHigh.game, gGraphicsEditObject,
                        editor->pickerAnimation, editor->pickerFrame));
    CopyCanvasLayerBuffer(&editor->framesWithoutSelection[gGraphicsEditFrame],
                    &editor->canvas[gGraphicsEditFrame][editor->canvasBuffer]);
    if (editor->toolStep == 5 && editor->selectionOptionGroup.selected == 1)
      FillCanvasRectangle(&editor->canvas[editor->selectionFrame][editor->canvasBuffer],
                      editor->selectionRect[0], editor->selectionRect[1],
                      editor->selectionRect[2], editor->selectionRect[3],
                      GetCanvasClearColor(editor));
  }
  UpdateUndoButton(editor);
}
