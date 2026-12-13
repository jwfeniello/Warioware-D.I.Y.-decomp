/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MarkNoteEditorEdited ov018_021e9834_usa_ghidra
#define SetSpriteAnimationIndex target_0200aa2c
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

extern void SetSpriteAnimationIndex();

#define ANIM_UNDO_ENABLED 0xAF
#define ANIM_UNDO_READY 0xB0

/* Called after each edit that saved an undo point: the first time, marks
 * undo as available and shows the undo button (widgets314C[9]) with
 * animation 0xAF; after an undo, switches the button back to animation
 * 0xB0. Either way the edit is no longer undone. */
void MarkNoteEditorEdited(NoteEditor *editor)
{
  if (editor->undoAvailable == 0) {
    editor->undoAvailable = 1;
    SetSpriteAnimationIndex(editor->widgets314C[9].image, ANIM_UNDO_ENABLED);
  }
  else if (editor->undone != 0) {
    SetSpriteAnimationIndex(editor->widgets314C[9].image, ANIM_UNDO_READY);
  }
  editor->undone = 0;
}
