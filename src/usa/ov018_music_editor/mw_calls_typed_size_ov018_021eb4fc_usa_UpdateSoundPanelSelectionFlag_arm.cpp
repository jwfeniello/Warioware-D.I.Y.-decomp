/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateScoreBlendStep ov018_021eb4fc_usa_UpdateSoundPanelSelectionFlag
/* NAMES END */
typedef signed char s8;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

/* Sets blendStep to 1 while a selection is being made, moved or shown, or
 * a note is being drawn (drawStep != -1), else to -1; the frame update
 * then moves blendLevel up or down by it. */
extern "C" void UpdateScoreBlendStep(NoteEditor *editor) {
  int state = editor->selectState;
  if (state == NOTE_SELECT_STRETCHING) {
    editor->blendStep = 1;
    return;
  }
  if (state == NOTE_SELECT_SELECTED) {
    editor->blendStep = 1;
    return;
  }
  if (state == NOTE_SELECT_MOVING) {
    editor->blendStep = 1;
    return;
  }
  if (editor->drawStep != -1)
    editor->blendStep = 1;
  else
    editor->blendStep = -1;
}
