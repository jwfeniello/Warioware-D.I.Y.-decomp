/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressZoomOutButton ov017_021e8930_usa_ghidra
#define ZoomOutGraphicsCanvas target_021e877c
/* NAMES END */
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
