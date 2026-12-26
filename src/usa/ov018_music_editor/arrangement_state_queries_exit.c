typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/music_editor.h"
#include "wwdiy/decls/main_data.h"

 ReplaceSceneMode();
 RequestSceneMode();
 MarkRecordPatternEdited();
 SaveSongUndoSnapshot();
extern u8 gSaveManagerHigh[];
extern s32 gMusicEditGame;
extern s32 target_021a2c20;
extern s32 target_021a2c4c;
extern s8 target_020c0b56;
extern s8 target_021a2b68;
extern u32 gMusicEditPatternIndex;
extern MusicSong *gMusicSong;
extern MusicSong *gMusicEditSong;
extern u8 target_021a2b60;
extern u8 target_021a2b6a;
extern u8 target_021a2b75;
s32 target_021f7928(ArrangementScene *scene); /* IsArrangementHighlighting */

/* Song bytes are read unsigned in retail, hence the (u8) casts below. */

/* Returns whether the song's pattern_slots byte is at most 2. */
s32 IsArrangementModeAtMost2(void) {
    if ((u8)gMusicSong->pattern_slots <= 2U) {
        return 1;
    }
    return 0;
}

/* Goes to the shop (scene mode 4) at its games booth, with message 0x5000B
 * "Select the product you want to import a phrase from." The shop replaces
 * this screen on the scene stack. */
void GoImportPhraseFromGames(ArrangementScene *scene) {
    ReplaceSceneMode(scene->sceneManager, 4);
    gShopEntryBooth = 0;
    gShopEntryMessage = 3;
    gShopEntryMode = 2;
    gShopFreshEntry = 0;
    gShopEntryHome = 1;
    target_020c0b56 = 1;
    target_021a2b68 = 1;
}

/* Returns the song's option byte, or target_021a2b60 in mode 5 while
 * target_021a2b75 is clear. */
s32 GetShownSongOption(ArrangementScene *scene) {
    if ((target_021f7928(scene) != 0) && (target_021a2b75 == 0)) {
        return target_021a2b60;
    }
    return (u8)gMusicSong->option;
}

/* As GoImportPhraseFromRecords, but the shop starts from its default place
 * (gShopFreshEntry). */
void GoImportPhraseFromRecordsFresh(ArrangementScene *scene) {
    RequestSceneMode(scene->sceneManager, 4);
    gShopEntryBooth = 1;
    gShopEntryMessage = 5;
    gShopEntryMode = 2;
    gShopFreshEntry = 1;
    gShopEntryHome = 1;
    target_020c0b56 = 1;
    target_021a2b68 = 1;
}

/* Returns whether the scene is in ARRANGE_HIGHLIGHTING (5). */
s32 IsArrangementHighlighting(ArrangementScene *scene) {
    if (scene->mode == ARRANGE_HIGHLIGHTING) {
        return 1;
    }
    return 0;
}

/* Returns the song's tempo index, or target_021a2b6a in mode 5 while
 * target_021a2b75 is clear. */
u8 GetShownSongTempo(ArrangementScene *scene) {
    if ((target_021f7928(scene) != 0) && (target_021a2b75 == 0)) {
        return target_021a2b6a;
    }
    return gMusicSong->tempo;
}

/* The three IsSoundOptionFlagNClear functions: 1 if the edit lock is
 * MUSIC_EDIT_UNLOCKED, 0 if it is MUSIC_EDIT_LOCKED, otherwise whether song
 * byte N (reserved[N - 3]) is 0. */
s32 IsSoundOptionFlag3Clear(void) {
    if (gEditLock == MUSIC_EDIT_UNLOCKED) {
        return 1;
    }
    if (gEditLock == MUSIC_EDIT_LOCKED) {
        return 0;
    }
    if ((u8)gMusicSong->reserved[0] == 0) {
        return 1;
    }
    return 0;
}

/* Goes to the shop (scene mode 4) at its records booth, with message 0x5000D
 * "Select the product you want to import a phrase from." */
void GoImportPhraseFromRecords(ArrangementScene *scene) {
    RequestSceneMode(scene->sceneManager, 4);
    gShopEntryBooth = 1;
    gShopEntryMessage = 5;
    gShopEntryMode = 2;
    gShopFreshEntry = 0;
    gShopEntryHome = 1;
    target_020c0b56 = 1;
    target_021a2b68 = 1;
}

/* See IsSoundOptionFlag3Clear; tests reserved[2]. */
s32 IsSoundOptionFlag5Clear(void) {
    if (gEditLock == MUSIC_EDIT_UNLOCKED) {
        return 1;
    }
    if (gEditLock == MUSIC_EDIT_LOCKED) {
        return 0;
    }
    if ((u8)gMusicSong->reserved[2] == 0) {
        return 1;
    }
    return 0;
}

/* Leaves the arrangement view for the pattern editor (scene mode 0xC): saves
 * an undo snapshot, makes gMusicSong the song being edited with the
 * selected slot as the pattern, and keeps its option and tempo. */
void PrepareSongEditorExit(ArrangementScene *scene) {
    SaveSongUndoSnapshot();
    RequestSceneMode(scene->sceneManager, 0xC);
    MarkRecordPatternEdited(*(s32 *)(gSaveManagerHigh + 0xB2C), gArrangementSelectedSlot);
    gMusicEditGame = target_021a2c20;
    gMusicEditSong = gMusicSong;
    target_021a2c4c = 0;
    gMusicEditOption = (u8)gMusicSong->option;
    gMusicEditTempo = (u8)gMusicSong->tempo;
    gMusicEditPatternIndex = gArrangementSelectedSlot;
}

/* Returns whether the scene is in mode 1 (meaning not known). */
s32 IsArrangementPlaying(ArrangementScene *scene) {
    if (scene->mode == 1) {
        return 1;
    }
    return 0;
}

/* See IsSoundOptionFlag3Clear; tests reserved[1]. */
s32 IsSoundOptionFlag4Clear(void) {
    if (gEditLock == MUSIC_EDIT_UNLOCKED) {
        return 1;
    }
    if (gEditLock == MUSIC_EDIT_LOCKED) {
        return 0;
    }
    if ((u8)gMusicSong->reserved[1] == 0) {
        return 1;
    }
    return 0;
}

