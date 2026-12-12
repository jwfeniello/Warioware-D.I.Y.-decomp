/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CompareTrackPhrase ov018_021ebf30_usa_CompareTrackPhrase
#define gMusicEditPatternIndex target_021a2bac
#define gMusicEditSong target_021a2c50
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music.h"

/* The music editor holds a second song at 0x2B77A (header, then patterns at
 * 0x2B781; LoadSoundPatternPreview fills it from a file). */
struct MusicEditor {
  u8 pad[0x2b781];
  MusicPattern patterns[1];
};
extern "C" {
extern u8 *gMusicEditSong;
extern int gMusicEditPatternIndex;
}

/* Returns 0 if, in the first (first != 0) or second half of the steps of
 * melodic track `track`, some note of the editor's own song (pattern
 * gMusicEditPatternIndex) is not the same note in the pattern being edited;
 * otherwise 1. Steps without a note in the editor's song are ignored. Always 1
 * for the rhythm track. */
extern "C" int CompareTrackPhrase(MusicEditor *editor, int track, int first) {
  if (track != 4) {
    int lo = first ? 0 : MUSIC_STEPS / 2, hi = first ? MUSIC_STEPS / 2 : MUSIC_STEPS;
    for (int step = lo; step < hi; ++step) {
      /* editor->patterns[...] and ((MusicSong *)gMusicEditSong)->patterns[...],
       * written as pointer arithmetic to match. */
      int note = ((MusicPattern *)((u8 *)editor + 0x2b781))[gMusicEditPatternIndex].notes[track][step];
      if (note != MUSIC_NO_NOTE &&
          note != ((MusicPattern *)(gMusicEditSong + MUSIC_SONG_PATTERNS_OFFSET))[gMusicEditPatternIndex].notes[track][step])
        return 0;
    }
  }
  return 1;
}
