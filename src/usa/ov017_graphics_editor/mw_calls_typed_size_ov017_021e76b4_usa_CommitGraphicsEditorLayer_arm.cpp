/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CommitGraphicsEditorLayer ov017_021e76b4_usa_CommitGraphicsEditorLayer
#define CopyCanvasLayerBuffer target_02012c1c
#define GetDisplayChild target_0201168c
#define SetPromptTextFromTable target_02037cb4
#define FillCanvasRectangle target_02013a84
#define GetSpriteTileOffsetForEngine target_020168f8
#define PlaySoundEffect target_02005ba4
#define ResetEditorIdleTimer target_02039d3c
#define GetCanvasClearColor target_021f5de8
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
u8 *GetDisplayChild(GraphicsButtonGroup *, int);
void SetPromptTextFromTable(GraphicsEditor *, u8 *, int), CopyCanvasLayerBuffer(GraphicsCanvas *, GraphicsCanvas *),
    FillCanvasRectangle(GraphicsCanvas *, int, int, int, int, int), GetSpriteTileOffsetForEngine(GraphicsTileLayer *),
    PlaySoundEffect(GraphicsSound *, int), ResetEditorIdleTimer(GraphicsEditor *);
int GetCanvasClearColor(GraphicsEditor *); /* canvas clear colour */
}

/* Press handler of the selectionOptionGroup options: shows the option's prompt. While
 * step 5 runs it marks the canvas changed, copies framesWithoutSelection back into
 * every frame's current surface, for option 1 clears selectionRect of
 * selectionFrame with the clear colour, and refreshes that frame's sub
 * engine copy and tile layer. */
extern "C" void CommitGraphicsEditorLayer(GraphicsEditor *editor) {
  SetPromptTextFromTable(
      editor, GetDisplayChild(&editor->selectionOptionGroup, editor->selectionOptionGroup.selected), 0);
  if (editor->toolStep == 5) {
    editor->canvasChanged = 1;
    for (int i = 0; i < 4; i++)
      CopyCanvasLayerBuffer(&editor->canvas[i][editor->canvasBuffer],
                            &editor->framesWithoutSelection[i]);
    if (editor->selectionOptionGroup.selected == 1)
      FillCanvasRectangle(&editor->canvas[editor->selectionFrame][editor->canvasBuffer],
                          editor->selectionRect[0], editor->selectionRect[1],
                          editor->selectionRect[2], editor->selectionRect[3],
                          GetCanvasClearColor(editor));
    int frame = editor->selectionFrame;
    CopyCanvasLayerBuffer(&editor->subCanvas[frame],
                          &editor->canvas[frame][editor->canvasBuffer]);
    GetSpriteTileOffsetForEngine(&editor->subLayers[editor->selectionFrame]);
  }
  PlaySoundEffect(&editor->soundEffects, 5);
  ResetEditorIdleTimer(editor);
}
