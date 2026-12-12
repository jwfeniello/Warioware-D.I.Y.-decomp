/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsArrangementBarEditable ov018_021f7a8c_usa_context
#define gMusicSong target_021a2c1c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/music.h"

extern s32 target_021a2c24; /* 0: all allowed, 1: none, else per song flags */
extern MusicSong *gMusicSong;

/* Returns 1 if target_021a2c24 is 0, 0 if it is 1, otherwise whether
 * extra[0] of pattern `slot` of gMusicSong is 0. */
s32 IsArrangementBarEditable(s32 editor, s32 slot) {
    if (target_021a2c24 == 0) {
        return 1;
    }
    if (target_021a2c24 == 1) {
        return 0;
    }
    /* (u8): retail reads the byte unsigned. */
    if ((u8)gMusicSong->patterns[slot].extra[0] == 0) {
        return 1;
    }
    return 0;
}
