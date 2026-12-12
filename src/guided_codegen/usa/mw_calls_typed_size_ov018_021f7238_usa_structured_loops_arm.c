/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MoveSongPattern ov018_021f7238_usa_structured_loops
#define gMusicSong target_021a2c1c
#define CopySoundPattern target_021f719c
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

void CopySoundPattern(ArrangementScene *, MusicPattern *, MusicPattern *);
extern MusicSong *gMusicSong;

/* Moves the pattern at slot `from` so that it ends up before the pattern
 * that was at slot `to`: the patterns in between shift by one slot towards
 * `from`. Each copy goes through CopySoundPattern(scene, source,
 * destination); the moved pattern is kept in a local copy meanwhile. */
void MoveSongPattern(ArrangementScene *scene, s32 from, s32 to) {
    MusicPattern saved;
    s32 i;

    CopySoundPattern(scene, &gMusicSong->patterns[from], &saved);
    if (from < to) {
        for (i = from + 1; i < to; i++) {
            CopySoundPattern(scene, &gMusicSong->patterns[i], &gMusicSong->patterns[i - 1]);
        }
        CopySoundPattern(scene, &saved, &gMusicSong->patterns[to - 1]);
        return;
    }
    for (i = from - 1; i >= to; i--) {
        CopySoundPattern(scene, &gMusicSong->patterns[i], &gMusicSong->patterns[i + 1]);
    }
    CopySoundPattern(scene, &saved, &gMusicSong->patterns[to]);
}
