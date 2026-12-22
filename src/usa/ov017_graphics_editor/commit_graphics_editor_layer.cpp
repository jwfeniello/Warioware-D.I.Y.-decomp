typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"
#include "wwdiy/decls/main_system.h"

extern "C" {
u8 *GetDisplayChild(GraphicsButtonGroup *, int);
void ShowDefaultButtonHint(GraphicsEditor *, u8 *, int),
    CopyCanvasLayerBuffer(GraphicsCanvas *, GraphicsCanvas *),
    FillCanvasRectangle(GraphicsCanvas *, int, int, int, int, int),
    QueueTileLayerUpload(GraphicsTileLayer *),
    ResetEditorIdleTimer(GraphicsEditor *);
int GetCanvasClearColor(GraphicsEditor *); /* canvas clear colour */
}

/* Press handler of the selectionOptionGroup options: shows the option's prompt. While
 * step 5 runs it marks the canvas changed, copies framesWithoutSelection back into
 * every frame's current surface, for option 1 clears selectionRect of
 * selectionFrame with the clear colour, and refreshes that frame's sub
 * engine copy and tile layer. */
extern "C" void CommitGraphicsEditorLayer(GraphicsEditor *editor) {
  ShowDefaultButtonHint(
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
    QueueTileLayerUpload(&editor->subLayers[editor->selectionFrame]);
  }
  PlaySoundEffect(&editor->soundEffects, 5);
  ResetEditorIdleTimer(editor);
}
