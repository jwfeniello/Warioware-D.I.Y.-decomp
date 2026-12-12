/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallReleaseSongArrangementResources ov018_021ed494_usa_m2c
#define LoadSoundPanelPalette ov018_021ec2e4_usa_m2c
#define IsEditedPatternLocked ov018_021ec084_usa_m2c
#define ReleaseSongArrangementResources target_021eeb3c
#define gEditLock target_021a2c24
#define CopyGraphicsDataToVram target_02008f1c
#define gBgLayers target_021a0ad0
#define gMusicEditPatternIndex target_021a2bac
#define gMusicEditSong target_021a2c50
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

 CopyGraphicsDataToVram();
 ReleaseSongArrangementResources();
extern s32 gBgLayers;
extern s32 gMusicEditPatternIndex;
extern s32 gEditLock; /* edit lock, MUSIC_EDIT_* */
extern MusicSong *gMusicEditSong;

/* Wrapper for ReleaseSongArrangementResources. */
void CallReleaseSongArrangementResources(void) {
    ReleaseSongArrangementResources();
}

/* Copies images[5] of the note editor into VRAM. It is called through the
 * note editor's callback table. */
void LoadSoundPanelPalette(NoteEditor *editor) {
    CopyGraphicsDataToVram(&gBgLayers, 0, editor->images[5].data, 0, (s32) editor->images[5].size);
}

/* Returns whether the pattern being edited is locked: never when the edit
 * lock is MUSIC_EDIT_UNLOCKED, always when it is MUSIC_EDIT_LOCKED, and
 * otherwise when extra[0] of the pattern is set. IsArrangementBarEditable
 * (021f7a8c) makes the opposite test on a pattern of gMusicSong. */
s32 IsEditedPatternLocked(void) {
    if (gEditLock == MUSIC_EDIT_UNLOCKED) {
        return 0;
    }
    if (gEditLock == MUSIC_EDIT_LOCKED) {
        return 1;
    }
    /* (u8): retail reads the byte unsigned. */
    if ((u8)gMusicEditSong->patterns[gMusicEditPatternIndex].extra[0] != 0) {
        return 1;
    }
    return 0;
}
