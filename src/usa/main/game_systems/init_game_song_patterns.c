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
