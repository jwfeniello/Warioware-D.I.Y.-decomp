/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateUndoButton ov017_021f3434_usa_ghidra
#define SetSpriteAnimationIndex target_0200aa2c
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern void SetSpriteAnimationIndex();

#define UNDO_ICON 0xd4 /* shown on the first change */
#define UNDO_ICON_AGAIN 0xd5 /* shown when a change follows an undo */

/* Called after an edit; plays no sound. When the edit saved an undo
 * snapshot (undoSaved), makes the undo button available (icon 0xD4) or,
 * if the last press was an undo, sets its icon back to 0xD5 (undo, not
 * redo); clears undoDone and undoSaved for the next action. */
void UpdateUndoButton(GraphicsEditor *editor)
{
  if (editor->undoSaved == '\0') {
    return;
  }
  if (editor->undoAvailable == '\0') {
    editor->undoAvailable = 1;
    SetSpriteAnimationIndex(editor->buttons[BUTTON_UNDO].image, UNDO_ICON);
  }
  else if (editor->undoDone != '\0') {
    SetSpriteAnimationIndex(editor->buttons[BUTTON_UNDO].image, UNDO_ICON_AGAIN);
  }
  editor->undoDone = 0;
  editor->undoSaved = 0;
  return;
}
