typedef unsigned int u32;
#include "wwdiy/graphics_editor.h"

extern void ZoomOutGraphicsCanvas();

/* Press handler of the zoom out button: as SelectTransferChoiceNext, at
 * zoomMin. */
void PressZoomOutButton(GraphicsEditor *editor, GraphicsWidget *button)

{
  if (editor->zoom <= editor->zoomMin) {
    if (editor->zoomChanged == '\0') {
      return;
    }
    editor->zoomChanged = 0;
  }
  ZoomOutGraphicsCanvas(editor, button);
  return;
}
