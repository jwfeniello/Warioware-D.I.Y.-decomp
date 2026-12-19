/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetWorkGame main_020308a0_usa_m2c_consensus_control_sweep_sp2p4_indexed_0_0_do_s
#define StartGameBackground target_0202ea58
/* NAMES END */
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
