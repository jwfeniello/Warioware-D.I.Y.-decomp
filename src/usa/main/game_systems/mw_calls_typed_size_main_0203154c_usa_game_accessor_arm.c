/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetGameSongDrum main_0203154c_usa_game_accessor
/* NAMES END */
#include "wwdiy/microgame_engine.h"
#include "wwdiy/music.h"

/* A saved game up to the drums of pattern 0 of its song
 * (MusicPattern.drums), read as rows of MUSIC_STEPS. */
struct GameSongDrums {
    unsigned char reserved[GAME_SONG + MUSIC_SONG_PATTERNS_OFFSET + MUSIC_PATTERN_DRUMS_OFFSET];
    signed char drums[][MUSIC_STEPS];
};

/* Returns the drum of row `row` at step `step` of pattern 0 of the game's
 * song (MUSIC_NO_NOTE for none). */
int GetGameSongDrum(struct GameSongDrums *game, int row, int step) {
    return game->drums[row][step];
}
