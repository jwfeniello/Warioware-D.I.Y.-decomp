/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSoundPanelButtonState ov018_021ebfc8_usa_SetSoundPanelButtonState
#define SetEntryAnimation target_02011960
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
extern "C" void SetEntryAnimation(void *, int, int);

/* Stores `state` in flag2B778 and shows it as the animation of
 * widgets314C[1]. ShowSoundEditorPromptWindow opens its prompt only while
 * the flag is 0. */
extern "C" void SetSoundPanelButtonState(NoteEditor *editor, int state) {
  editor->flag2B778 = state;
  SetEntryAnimation(&editor->widgets314C[1], editor->flag2B778, 0);
}
