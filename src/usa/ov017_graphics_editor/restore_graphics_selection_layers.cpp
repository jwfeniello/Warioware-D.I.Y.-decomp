typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_menu_ui.h"
#include "wwdiy/decls/main_system.h"

extern "C" {
void CopyCanvasLayerBuffer(GraphicsCanvas *destination, GraphicsCanvas *source),
    QueueTileLayerUpload(GraphicsTileLayer *),
    UpdateFrameIndicator(GraphicsEditor *),
    UpdateGraphicsMenuObjects(GraphicsEditor *, int);
}

/* Puts a lifted selection (tool step 5) back: every frame and its sub
 * engine copy return to framesWithoutSelection, the state before the selection was
 * lifted. Shows prompt 0xF0066, turns the selection option buttons on,
 * buttons[6]-[10] off and buttons[25] on, goes to step 7 and plays
 * sound 6. */
extern "C" void RestoreGraphicsSelectionLayers(GraphicsEditor *editor) {
  if (editor->toolStep != GRAPHICS_STEP_SELECTION_MADE)
    return;
  editor->canvasChanged = 1;
  editor->selectionLifted = 0;
  ShowBarTextThenDefault(editor, GetMessageString(gMessageBank, 0xf0066));
  for (int i = 0; i < GRAPHICS_CANVAS_FRAMES; i++) {
    GraphicsCanvas *frame = editor->canvas[i];
    CopyCanvasLayerBuffer(&frame[editor->canvasBuffer], &editor->framesWithoutSelection[i]);
    CopyCanvasLayerBuffer(&editor->subCanvas[i], &frame[editor->canvasBuffer]);
    QueueTileLayerUpload(&editor->subLayers[i]);
  }
  UpdateFrameIndicator(editor);
  UpdateGraphicsMenuObjects(editor, 0);
  editor->selectionOptionButtons[0].widget.active = 1;
  editor->selectionOptionButtons[1].widget.active = 1;
  editor->buttons[6].active = 0;
  editor->buttons[7].active = 0;
  editor->buttons[8].active = 0;
  editor->buttons[9].active = 0;
  editor->buttons[10].active = 0;
  editor->buttons[25].active = 1;
  editor->toolStep = GRAPHICS_STEP_SELECTION_DONE;
  PlaySoundEffect(&editor->soundEffects, 6);
}
