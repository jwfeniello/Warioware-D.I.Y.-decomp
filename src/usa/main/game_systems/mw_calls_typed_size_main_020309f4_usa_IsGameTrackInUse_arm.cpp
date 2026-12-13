/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsGameSongPatternUsed main_020309f4_usa_IsGameTrackInUse
#define IsMusicPatternEmpty target_0202e728
/* NAMES END */
#include "wwdiy/microgame_engine.h"
#include "wwdiy/music.h"

// A MusicPattern with its blank mark (extra[1], 0x110) as an unsigned byte:
// MusicPattern.extra is signed and the test then compiles differently.
struct PatternView {
  u8 data[0x110];
  u8 blank;  // MusicPattern.extra[1]: 1 in a blank pattern (InitTrackEntries)
  u8 pad[3];
};
// A saved game up to the patterns of its song (GAME_SONG + 7).
struct GameSongPatterns {
  u8 bytes[GAME_SONG + MUSIC_SONG_PATTERNS_OFFSET];
  PatternView patterns[GAME_SONG_PATTERNS];
};
extern "C" int IsMusicPatternEmpty(PatternView *);  // MusicPattern *

// Returns 0 when pattern `index` of the game's song is still blank: no notes
// or drums and the blank mark set; otherwise 1.
extern "C" int IsGameSongPatternUsed(GameSongPatterns *game, int index) {
  int blank = 0;
  PatternView *pattern = &game->patterns[index];
  if (IsMusicPatternEmpty(pattern) && pattern->blank)
    blank = 1;
  return !blank;
}
