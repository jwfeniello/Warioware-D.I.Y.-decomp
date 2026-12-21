#include "wwdiy/microgame_engine.h"
#include "wwdiy/music.h"

/* A saved game up to pattern 0 of its song (MusicPattern.notes), read as
 * rows of MUSIC_STEPS. */
struct GameSongNotes {
    unsigned char reserved[GAME_SONG + MUSIC_SONG_PATTERNS_OFFSET];
    signed char notes[][MUSIC_STEPS];
};

/* Returns the note of melodic track `track` at step `step` of pattern 0 of
 * the game's song (MUSIC_NO_NOTE for none). */
int GetGameSongNote(struct GameSongNotes *game, int track, int step) {
    return game->notes[track][step];
}
