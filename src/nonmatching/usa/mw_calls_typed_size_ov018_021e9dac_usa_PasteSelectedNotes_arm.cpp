/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PasteSelectedNotes ov018_021e9dac_usa_PasteSelectedNotes
#define gMusicEditSong target_021a2c50
#define gMusicEditPatternIndex target_021a2bac
#define gMusicEditTrack target_021a2c48
#define RestoreSongNoteBackup target_021e9918
#define ClearSelectedNoteRange target_021e9b68
#define gMessageBank target_021a2760
#define ConfigureScoreTouchRegion target_021ea214
#define SetMusicSettingSpriteFrame107 target_021eae58
#define SetMusicSettingSpriteFrame10C target_021eaeac
#define SetPromptTextImmediate target_02039814
#define SetSoundEditorPanelFlags_021e6f48 target_021e6f48
#define CopyTrackSettingsFromEditor target_021e973c
#define PlaySoundEditorOpenCloseSound target_021e9834
#define GetMessageString target_0200c3cc
#define _s32_div_f target_020b3f68
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music.h"

extern "C" {
extern MusicSong *gMusicEditSong;
extern int gMusicEditPatternIndex, gMusicEditTrack;
extern u8 gMessageBank[];
void ConfigureScoreTouchRegion(u8 *), SetMusicSettingSpriteFrame107(u8 *, int),
    SetMusicSettingSpriteFrame10C(u8 *, int), SetPromptTextImmediate(u8 *, int),
    SetSoundEditorPanelFlags_021e6f48(u8 *, int), CopyTrackSettingsFromEditor(u8 *), PlaySoundEditorOpenCloseSound(u8 *);
int GetMessageString(u8 *, int);
}
extern "C" {
void RestoreSongNoteBackup(u8 *), ClearSelectedNoteRange(u8 *);
int _s32_div_f(int, int);
}

#define INT_AT(o) (*(int *)(editor + (o)))
#define STEP_WIDTH 12       /* pixels per step */
#define NOTE_HEIGHT 6       /* pixels per melodic note slot */
#define DRUM_HEIGHT 11      /* pixels per drum id */
#define NOTE_SLOTS 25
#define DRUM_IDS 14
/* Copied notes: 16 steps of the melodic track at 0x2bdf9, then 4 drum rows
 * of 16 steps at 0x2be09. */
#define CLIPBOARD_NOTES 0x2bdf9
#define CLIPBOARD_DRUMS 0x2be09

/* Drops the dragged selection into the edited pattern, when the mode at
 * 0x2b744 is 2 or 3. Saves the note data, clears the selected range, then
 * writes the copied notes at the steps the selection now covers, shifted by
 * the vertical drag distance. Notes pushed out of range become empty. */
extern "C" void PasteSelectedNotes(u8 *editor) {
  int mode;
  mode = INT_AT(0x2b744);
  if (mode != 2 && mode != 3)
    return;
  RestoreSongNoteBackup(editor);
  ClearSelectedNoteRange(editor);
  int dx = INT_AT(0x2bf10), first = INT_AT(0x2b74c),
      from = first + (INT_AT(0x2bf00) + dx) / STEP_WIDTH,
      to = first + (INT_AT(0x2bf08) + dx) / STEP_WIDTH;
  if (gMusicEditTrack != 4) {
    int delta = (INT_AT(0x2bf04) + INT_AT(0x2bf14)) / NOTE_HEIGHT;
    for (int step = from; step < to; ++step)
      if (step >= 0 && step < MUSIC_STEPS) {
        signed char note = (editor + (step - from))[CLIPBOARD_NOTES];
        if (note != MUSIC_NO_NOTE)
          note -= delta;
        if (note >= MUSIC_NO_NOTE && note < NOTE_SLOTS)
          gMusicEditSong->patterns[gMusicEditPatternIndex].notes[gMusicEditTrack][step] = note;
        else
          gMusicEditSong->patterns[gMusicEditPatternIndex].notes[gMusicEditTrack][step] = MUSIC_NO_NOTE;
      }
  } else {
    int delta = (INT_AT(0x2bf04) + INT_AT(0x2bf14)) / DRUM_HEIGHT;
    for (int step = from; step < to; ++step)
      if (step >= 0 && step < MUSIC_STEPS) {
        /* `mode` is reused as the drum row, as in the retail code. */
        mode = 0;
        if (mode < MUSIC_DRUM_ROWS) {
          do {
            signed char note = (editor + (step - from) + mode * 16)[CLIPBOARD_DRUMS];
            if (note != MUSIC_NO_NOTE)
              note -= delta;
            if (note >= MUSIC_NO_NOTE && note < DRUM_IDS)
              gMusicEditSong->patterns[gMusicEditPatternIndex].drums[mode][step] = note;
            else
              gMusicEditSong->patterns[gMusicEditPatternIndex].drums[mode][step] = MUSIC_NO_NOTE;
            ++mode;
          } while (mode < MUSIC_DRUM_ROWS);
        }
      }
  }
}
