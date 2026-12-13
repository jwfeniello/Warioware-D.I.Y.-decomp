/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsRecordSongPatternUsed main_02032090_usa_IsRecordTrackInUse
#define IsMusicPatternEmpty target_0202e728
/* NAMES END */
#include "wwdiy/save.h"
#include "wwdiy/music.h"

// A MusicPattern with its blank mark (extra[1], 0x110) as an unsigned byte,
// as in IsGameTrackInUse: MusicPattern.extra is signed.
struct PatternView {
  u8 data[0x110];
  u8 blank;  // MusicPattern.extra[1]: 1 in a blank pattern (InitTrackEntries)
  u8 pad[3];
};
// A record (song creation) up to the patterns of its song: the
// CreationHeader and the MusicSong header.
struct RecordSongHeader {
  u8 bytes[SAVE_HEADER_SIZE + MUSIC_SONG_PATTERNS_OFFSET];
};
extern "C" int IsMusicPatternEmpty(PatternView *);  // MusicPattern *

// The record version of IsGameTrackInUse: returns 0 when pattern `index`
// of the record's song is still blank (no notes or drums and the blank
// mark set), otherwise 1.
extern "C" int IsRecordSongPatternUsed(RecordSongHeader *record, int index) {
  int blank = 0;
  PatternView *pattern = ((PatternView *)(record + 1)) + index;
  if (IsMusicPatternEmpty(pattern) && pattern->blank)
    blank = 1;
  return !blank;
}
