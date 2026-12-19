/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateScorePageButton ov018_021eb3a4_usa_PositionSoundPanelWidget
#define gNoteEditorCallbacks target_02207820
#define SetEntryAnimation target_02011960
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

extern "C" {
extern MusicCallback gNoteEditorCallbacks[]; /* the note editor's callback table */
void SetEntryAnimation(MusicWidget *, int, int);
}

/* The page button (widgets314C[8]) of the score: on the first page
 * (firstVisibleStep 0) it shows animation 0 with table handler 28, on the
 * last (16) animation 1 with handler 107. Between them it is left as it
 * is. */
extern "C" void UpdateScorePageButton(NoteEditor *editor) {
  MusicWidget *button = &editor->widgets314C[8];
  if (editor->firstVisibleStep == 0) {
    SetEntryAnimation(button, 0, 0);
    MusicCallback callback = gNoteEditorCallbacks[28];
    callback.word[1] -= 112;
    button->callback6C = callback;
  }
  if (editor->firstVisibleStep == MUSIC_STEPS - NOTE_EDITOR_VISIBLE_STEPS) {
    SetEntryAnimation(button, 1, 0);
    MusicCallback callback = gNoteEditorCallbacks[107];
    callback.word[1] -= 112;
    button->callback6C = callback;
  }
}
