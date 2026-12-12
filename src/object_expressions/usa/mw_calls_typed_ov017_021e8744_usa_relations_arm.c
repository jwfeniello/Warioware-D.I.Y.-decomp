/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressZoomInButton ov017_021e8744_usa_relations
#define ZoomInGraphicsCanvas target_021e8598
/* NAMES END */
typedef unsigned int u32;
#include "wwdiy/graphics_editor.h"

extern void ZoomInGraphicsCanvas();

/* Press handler of the zoom in button. At zoomMax only the first press
 * after a zoom change goes on to ZoomInGraphicsCanvas (which then plays
 * the refusal sound); zoomChanged is cleared. */
void PressZoomInButton(GraphicsEditor *editor, GraphicsWidget *button)

{
  if (editor->zoom >= editor->zoomMax) {
    if ('\0' == editor->zoomChanged) {
      return;
    }
    editor->zoomChanged = 0;
  }
  ZoomInGraphicsCanvas(editor, button);
  return;
}
