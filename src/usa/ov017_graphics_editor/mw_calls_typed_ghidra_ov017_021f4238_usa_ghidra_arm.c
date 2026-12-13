/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetAnimationTimer ov017_021f4238_usa_ghidra
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

/* Stops the animation preview's timer (playerList) at 0 when it has run
 * forward; negative values (ToggleEditorAnimationMode sets -0x8000) stay. */
void ResetAnimationTimer(GraphicsEditor *editor)
{
  if (0 < editor->playerList.timer) {
    editor->playerList.timer = 0;
  }
  return;
}
