/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearSelectedNoteRange ov018_021e9b68_usa_ClearSelectedNoteRange
#define gMusicEditSong target_021a2c50
#define gMusicEditPatternIndex target_021a2bac
#define gMusicEditTrack target_021a2c48
#define gMessageBank target_021a2760
#define ConfigureScoreTouchRegion target_021ea214
#define SetMusicSettingSpriteFrame107 target_021eae58
#define SetMusicSettingSpriteFrame10C target_021eaeac
#define SetPromptTextImmediate target_02039814
#define SetSoundEditorPanelFlags_021e6f48 target_021e6f48
#define CopyTrackSettingsFromEditor target_021e973c
#define PlaySoundEditorOpenCloseSound target_021e9834
#define GetMessageString target_0200c3cc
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

#define SELECTION_TRACK (*(int *)(editor + 0x2bf18))
#define SELECTION_START (*(int *)(editor + 0x2bf1c))
#define SELECTION_END (*(int *)(editor + 0x2bf20)) /* exclusive */

/* If the halfword at 0x2d7a is 1, clears the selected steps of the edited
 * pattern: on a melodic track the notes from the selection start up to its
 * end, on the rhythm track every drum row of those steps. */
extern "C" void ClearSelectedNoteRange(u8 *editor) {
  if (*(short *)(editor + 0x2d7a) != 1)
    return;
  int track = SELECTION_TRACK;
  if (track >= 0 && track <= 3) {
    for (int step = SELECTION_START; step < SELECTION_END; ++step) {
      int index = gMusicEditPatternIndex;
      u8 *song = (u8 *)gMusicEditSong;
      int track = SELECTION_TRACK;
      /* notes[track][step] of the edited pattern; this shape matches the
       * retail code, song->patterns[index].notes[track][step] does not. */
      long row = (long)(song + index * sizeof(MusicPattern)) + (track << 5);
      ((signed char *)(row + step))[MUSIC_SONG_PATTERNS_OFFSET] = MUSIC_NO_NOTE;
    }
  } else if (track == 4) {
    for (int step = SELECTION_START; step < SELECTION_END; ++step)
      for (int row = 0; row < MUSIC_DRUM_ROWS; ++row)
        /* drums[row][step]; the pattern address is formed this way to match */
        ((MusicPattern *)((u8 *)gMusicEditSong + gMusicEditPatternIndex * sizeof(MusicPattern) +
                          MUSIC_SONG_PATTERNS_OFFSET))->drums[row][step] = MUSIC_NO_NOTE;
  }
}
