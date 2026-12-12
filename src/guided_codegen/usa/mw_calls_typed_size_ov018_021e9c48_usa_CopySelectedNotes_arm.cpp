/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopySelectedNotes ov018_021e9c48_usa_CopySelectedNotes
#define gMusicEditPatternIndex target_021a2bac
#define gMusicEditTrack target_021a2c48
#define gMusicEditSong target_021a2c50
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music.h"
extern "C" {
extern MusicSong *gMusicEditSong;
extern int gMusicEditPatternIndex, gMusicEditTrack;
}

/* Copy buffers in the editor: 16 steps of the melodic track, and 4 rows of
 * 16 steps of the rhythm track. */
#define CLIP_NOTES 0x2bdf9
#define CLIP_DRUMS 0x2be09

/* Copies the selected steps of the edited track into the copy buffers.
 * The selection runs from x +0x2bf00 to x +0x2bf08 (12 px per step) on top
 * of the first visible step (editor +0x2b74c); at most 16 steps are
 * expected. The buffers are cleared to MUSIC_NO_NOTE first, and steps
 * outside 0-31 are skipped. */
extern "C" void CopySelectedNotes(u8 *editor) {
  for (int i = 0; i < 16; ++i) {
    ((signed char *)editor + i)[CLIP_NOTES] = MUSIC_NO_NOTE;
    for (int row = 0; row < MUSIC_DRUM_ROWS; ++row)
      ((signed char *)editor + i + row * 16)[CLIP_DRUMS] = MUSIC_NO_NOTE;
  }
  int first_step = *(int *)(editor + 0x2b74c);
  int from = first_step + *(int *)(editor + 0x2bf00) / 12,
      to = first_step + *(int *)(editor + 0x2bf08) / 12;
  if (gMusicEditTrack != 4) {
    for (int step = from; step < to; ++step)
      if (step >= 0 && step < MUSIC_STEPS) {
        /* patterns[gMusicEditPatternIndex].notes[gMusicEditTrack][step],
         * computed as an integer address to match the retail code. */
        long note = (long)(((long)gMusicEditSong + gMusicEditPatternIndex * (long)sizeof(MusicPattern)) +
                           (gMusicEditTrack << 5));
        note += step;
        (editor + (step - from))[CLIP_NOTES] = ((signed char *)note)[MUSIC_SONG_PATTERNS_OFFSET];
      }
  } else {
    for (int step = from; step < to; ++step)
      if (step >= 0 && step < MUSIC_STEPS)
        for (int row = 0; row < MUSIC_DRUM_ROWS; ++row)
          /* patterns[gMusicEditPatternIndex].drums[row][step], in the
           * retail operand order. */
          (editor + (step - from) + row * 16)[CLIP_DRUMS] =
              (step + (signed char *)&gMusicEditSong->patterns[gMusicEditPatternIndex] +
               (row << 5))[MUSIC_PATTERN_DRUMS_OFFSET];
  }
}
