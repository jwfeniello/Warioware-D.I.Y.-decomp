/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitGameSongPatterns main_020304f0_usa_related_routine
#define InitBlankMusicPattern target_0202e688
/* NAMES END */
#include "wwdiy/microgame_engine.h"
#include "wwdiy/music.h"


void InitBlankMusicPattern(MusicPattern *pattern);

/* Makes both patterns of a game's song blank (InitBlankMusicPattern). */
void InitGameSongPatterns(u8 *game) {
    int i;

    i = 0;
    do {
        InitBlankMusicPattern(&((MusicSong *)(game + GAME_SONG))->patterns[i]);
        i += 1;
    } while (i < GAME_SONG_PATTERNS);
}
