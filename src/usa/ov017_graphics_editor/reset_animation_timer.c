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
