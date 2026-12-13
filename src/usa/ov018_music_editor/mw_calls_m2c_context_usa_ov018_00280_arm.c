/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsArrangementBarEditable ov018_021f7a8c_usa_context
#define gEditLock target_021a2c24
#define gMusicSong target_021a2c1c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

extern s32 gEditLock; /* edit lock, MUSIC_EDIT_* */
extern MusicSong *gMusicSong;

/* Returns 1 if the edit lock is MUSIC_EDIT_UNLOCKED, 0 if it is
 * MUSIC_EDIT_LOCKED, otherwise whether extra[0] of pattern `slot` of
 * gMusicSong is 0. The scene is not used. */
s32 IsArrangementBarEditable(ArrangementScene *scene, s32 slot) {
    if (gEditLock == MUSIC_EDIT_UNLOCKED) {
        return 1;
    }
    if (gEditLock == MUSIC_EDIT_LOCKED) {
        return 0;
    }
    /* (u8): retail reads the byte unsigned. */
    if ((u8)gMusicSong->patterns[slot].extra[0] == 0) {
        return 1;
    }
    return 0;
}
