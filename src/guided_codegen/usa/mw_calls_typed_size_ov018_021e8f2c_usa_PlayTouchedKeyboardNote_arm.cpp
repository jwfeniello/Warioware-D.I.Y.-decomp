/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlayTouchedKeyboardNote ov018_021e8f2c_usa_PlayTouchedKeyboardNote
#define GetTouchHistoryEntry target_02005950
#define ClampInt_021de4e0 target_021de4e0
#define gMusicEditTrack target_021a2c48
#define gTouchInput target_020c97d8
#define gKeyboardKeyShapes target_021fb13c
#define GetTouchYRelative_021e6d90 target_021e6d90
#define PlayMelodicTrackNote target_021eb994
#define PlayDrumTrackNote target_021ebb68
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

extern "C" {
extern u8 gTouchInput[];  /* touch state passed to GetTouchHistoryEntry */
extern u8 gKeyboardKeyShapes[];  /* enum KeyShape per note slot */
unsigned short *GetTouchHistoryEntry(u8 *, int);
short GetTouchYRelative_021e6d90(MusicWidget *, int);
void ClampInt_021de4e0(int *, int, int),
    PlayMelodicTrackNote(NoteEditor *, int, int, int, int, int),
    PlayDrumTrackNote(NoteEditor *, int, int, int, int);
}
extern "C" int gMusicEditTrack;

#define KEYBOARD_BOTTOM 76  /* touch y of the bottom of the keyboard */

/* Plays the key under the stylus on the keyboard. The touch's height above
 * y = 76 picks the key: 6 px per note slot (0-24) on a melodic track, 11 px
 * per drum (0-13) on the rhythm track. On a melodic track, a touch on a
 * black key at or right of the keyboard's touchLeft goes to the white key
 * below (lower 4 px of the slot) or above, probably because the black keys
 * end there. The key plays only when it differs from lastTouchedNote. */
extern "C" void PlayTouchedKeyboardNote(NoteEditor *editor, MusicWidget *keyboard) {
  int touch = keyboard->touchId;
  short origin = keyboard->touchLeft;
  short dx = *GetTouchHistoryEntry(gTouchInput, touch) - origin;
  short y = GetTouchYRelative_021e6d90(keyboard, touch);
  if (gMusicEditTrack != MUSIC_RHYTHM_TRACK) {
    int height = KEYBOARD_BOTTOM - y;
    int note = height / KEY_SLOT_HEIGHT;
    ClampInt_021de4e0(&note, 0, MUSIC_NOTE_SLOTS - 1);
    if (gKeyboardKeyShapes[note] >= KEY_BLACK && dx >= 0) {
      if (height - note * KEY_SLOT_HEIGHT <= 3)
        --note;
      else
        ++note;
    }
    if (note != editor->lastTouchedNote) {
      editor->lastTouchedNote = note;
      PlayMelodicTrackNote(editor, 16, gMusicEditTrack, note, 1, 1);
    }
  } else {
    int drum = (KEYBOARD_BOTTOM - y) / DRUM_SLOT_HEIGHT;
    ClampInt_021de4e0(&drum, 0, MUSIC_DRUM_IDS - 1);
    if (drum != editor->lastTouchedNote) {
      editor->lastTouchedNote = drum;
      PlayDrumTrackNote(editor, 16, drum, 1, 1);
    }
  }
}
