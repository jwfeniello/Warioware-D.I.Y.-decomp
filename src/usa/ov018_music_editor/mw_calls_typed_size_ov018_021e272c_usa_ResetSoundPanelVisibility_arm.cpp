/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetSoundPanelVisibility ov018_021e272c_usa_ResetSoundPanelVisibility
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
extern "C" void SetControlVisibility(void *, int);

/* Clears flag24C4 and shows widgets314C[1] (shown while the flag is 0). */
extern "C" void ResetSoundPanelVisibility(NoteEditor *editor) {
  editor->flag24C4 = 0;
  SetControlVisibility(&editor->widgets314C[1], !(editor->flag24C4));
}
