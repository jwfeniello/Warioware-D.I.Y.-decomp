/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CompareTrackPhrase ov018_021ebf30_usa_CompareTrackPhrase
#define gMusicEditPatternIndex target_021a2bac
#define gMusicEditSong target_021a2c50
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

extern "C" {
extern u8 *gMusicEditSong;
extern int gMusicEditPatternIndex;
}

/* offsetof(NoteEditor, referencePatterns) */
#define REFERENCE_PATTERNS 0x2B781
MUSIC_EDITOR_FIELD(NoteEditor, referencePatterns, REFERENCE_PATTERNS);

/* Returns 0 if, in the first (first != 0) or second half of the steps of
 * melodic track `track`, some note of the reference song
 * (referencePatterns, loaded by LoadSoundPatternPreview; pattern
 * gMusicEditPatternIndex) is not the same note in the pattern being
 * edited; otherwise 1. Steps without a note in the reference are ignored.
 * Always 1 for the rhythm track. */
extern "C" int CompareTrackPhrase(NoteEditor *editor, int track, int first) {
  if (track != MUSIC_RHYTHM_TRACK) {
    int lo = first ? 0 : MUSIC_STEPS / 2, hi = first ? MUSIC_STEPS / 2 : MUSIC_STEPS;
    for (int step = lo; step < hi; ++step) {
      /* Both patterns are reached by pointer arithmetic from bytes, as the
       * retail code does; editor->referencePatterns[...] compiles
       * differently. */
      int note = ((MusicPattern *)((u8 *)editor + REFERENCE_PATTERNS))[gMusicEditPatternIndex].notes[track][step];
      if (note != MUSIC_NO_NOTE &&
          note != ((MusicPattern *)(gMusicEditSong + MUSIC_SONG_PATTERNS_OFFSET))[gMusicEditPatternIndex].notes[track][step])
        return 0;
    }
  }
  return 1;
}
