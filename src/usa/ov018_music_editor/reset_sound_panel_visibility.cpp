typedef unsigned char u8;
#include "wwdiy/music_editor.h"
extern "C" void SetControlVisibility(void *, int);

/* Clears flag24C4 and shows widgets314C[1] (shown while the flag is 0). */
extern "C" void ResetSoundPanelVisibility(NoteEditor *editor) {
  editor->flag24C4 = 0;
  SetControlVisibility(&editor->widgets314C[1], !(editor->flag24C4));
}
