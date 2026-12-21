#include "wwdiy/microgame_engine.h"
#include "wwdiy/music.h"

int StartGameBackground(void *);

/* MusicPattern.extra[1] of the game's first pattern: 1 while it is unused. */
#define PATTERN_0_UNUSED (GAME_SONG + MUSIC_SONG_PATTERNS_OFFSET + 0x110)

/* Gets the game being edited ready for the next one after it was shipped: an
 * empty background, the first pattern of the song in use, and every part of a
 * job unpainted. */
void ResetWorkGame(u8 *game) {
    int part;

    StartGameBackground(game);
    part = 0;
    game[PATTERN_0_UNUSED] = 0;
    do {
        *(game + GAME_PART_UNPAINTED + part) = 1;
        ++part;
    } while (part < GAME_PARTS);
}
