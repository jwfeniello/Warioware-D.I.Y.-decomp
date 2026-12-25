typedef unsigned char u8;
#include "wwdiy/music_editor.h"
#include "wwdiy/decls/main_data.h"
extern "C" {
extern MusicSong *gMusicEditSong;
extern int gMusicEditPatternIndex;
void RestoreSongNoteBackup(NoteEditor *), ClearSelectedNoteRange(NoteEditor *);
}

#define NOTE_HEIGHT 6       /* pixels per melodic note slot */
#define DRUM_HEIGHT 11      /* pixels per drum id */

#define EDITED_PATTERN gMusicEditSong->patterns[gMusicEditPatternIndex]
/* notes[gMusicEditTrack][step] and drums[row][step] of the edited pattern, in
 * the retail operand order. */
#define EDITED_NOTE(step) ((signed char *)&EDITED_PATTERN + (gMusicEditTrack << 5) + (step))[0]
#define EDITED_DRUM(row, step) \
  ((step) + (signed char *)&EDITED_PATTERN + ((row) << 5))[MUSIC_PATTERN_DRUMS_OFFSET]

/* Drops the dragged selection into the edited pattern, while a selection is
 * shown or dragged. Takes the note backup back, clears the selected range,
 * then writes the copied notes at the steps the selection now covers, shifted
 * by the vertical drag distance. Notes pushed out of range become empty. */
extern "C" void PasteSelectedNotes(NoteEditor *editor) {
  int mode = editor->selectState;
  if (mode != NOTE_SELECT_SELECTED && mode != NOTE_SELECT_MOVING)
    return;
  RestoreSongNoteBackup(editor);
  ClearSelectedNoteRange(editor);
  int moveX = editor->moveX;
  int first = editor->firstVisibleStep;
  int from = first + (editor->selectLeft + moveX) / NOTE_EDITOR_STEP_WIDTH,
      to = first + (editor->selectRight + moveX) / NOTE_EDITOR_STEP_WIDTH;
  if (gMusicEditTrack != MUSIC_RHYTHM_TRACK) {
    int moved = (editor->selectTop + editor->moveY) / NOTE_HEIGHT;
    for (int step = from; step < to; ++step)
      if (step >= 0 && step < MUSIC_STEPS) {
        signed char note = editor->clipNotes[step - from];
        if (note != MUSIC_NO_NOTE)
          note -= moved;
        if (note >= MUSIC_NO_NOTE && note < MUSIC_NOTE_SLOTS)
          EDITED_NOTE(step) = note;
        else
          EDITED_NOTE(step) = MUSIC_NO_NOTE;
      }
  } else {
    signed char note;
    int moved = (editor->selectTop + editor->moveY) / DRUM_HEIGHT;
    for (int step = from; step < to; ++step)
      if (step >= 0 && step < MUSIC_STEPS)
        /* `mode` is used again as the drum row, as in the retail code. */
        for (mode = 0; mode < MUSIC_DRUM_ROWS; ++mode) {
          note = editor->clipDrums[mode][step - from];
          if (note != MUSIC_NO_NOTE)
            note -= moved;
          if (note >= MUSIC_NO_NOTE && note < MUSIC_DRUM_IDS)
            EDITED_DRUM(mode, step) = note;
          else
            EDITED_DRUM(mode, step) = MUSIC_NO_NOTE;
        }
  }
}
