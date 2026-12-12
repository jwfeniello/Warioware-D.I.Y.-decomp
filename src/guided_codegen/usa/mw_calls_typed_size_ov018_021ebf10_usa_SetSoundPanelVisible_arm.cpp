/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSoundPanelVisible ov018_021ebf10_usa_SetSoundPanelVisible
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
extern "C" void SetControlVisibility(void *, int);

/* Stores `visible` in list174E4Visible and shows or hides list174E4 with it. */
extern "C" void SetSoundPanelVisible(NoteEditor *editor, int visible) {
  editor->list174E4Visible = visible;
  SetControlVisibility(&editor->list174E4, editor->list174E4Visible);
}
