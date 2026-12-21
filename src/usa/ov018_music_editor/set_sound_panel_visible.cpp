typedef unsigned char u8;
#include "wwdiy/music_editor.h"
extern "C" void SetControlVisibility(void *, int);

/* Stores `visible` in list174E4Visible and shows or hides list174E4 with it. */
extern "C" void SetSoundPanelVisible(NoteEditor *editor, int visible) {
  editor->list174E4Visible = visible;
  SetControlVisibility(&editor->list174E4, editor->list174E4Visible);
}
