/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsMakerTitleLocked ov012_021e9fb8_usa_m2c
#define CopyWorkGameWinConditions ov012_021ea0ec_usa_m2c
#define CopyWorkGameRules ov012_021ea0a0_usa_m2c
#define CopyWorkGameSong ov012_021ea080_usa_m2c
#define gWorkCreation target_021b5d24
#define gEditLock target_021a2c24
#define CopyGameSong target_0202fe9c
#define CopyGameRules target_0202fec0
#define CopyGameWinConditions target_0202fee4
#define gSaveManagerHigh target_021cad24
/* NAMES END */
typedef int s32;
#include "wwdiy/microgame_maker.h"
#include "wwdiy/save.h"

s32 CopyGameSong();
s32 CopyGameRules();
s32 CopyGameWinConditions();
extern s32 gWorkCreation; /* gSaveManager.workBuffers[1] (wwdiy/save.h) */
extern SaveManagerHigh gSaveManagerHigh;
extern s32 gEditLock;
/* data_021c5d24, gSaveManager + 0x23000 (SaveManager.savedCopy in
 * wwdiy/save.h); passed by value as the other creation. */
extern s32 target_021c5d24;

/* Values of gEditLock (docs/graphics_editor.md). */
#define EDIT_LOCK_NONE 0
#define EDIT_LOCK_ALL 1
/* A byte of the game's CreationHeader (titleLock) that locks editing
 * under the other lock modes. */
#define GAME_HEADER_LOCK 0xE9

/* Returns 1 when editing is locked: always under EDIT_LOCK_ALL, never
 * without a lock, otherwise when the game's header lock byte is set. */
s32 IsMakerTitleLocked(void) {
    if (gEditLock == EDIT_LOCK_NONE) {
        return 0;
    }
    if (gEditLock == EDIT_LOCK_ALL) {
        return 1;
    }
    if (gSaveManagerHigh.writeRecord->titleLock != 0) {
        return 1;
    }
    return 0;
}

/* Copy one block of the game (the win conditions at 0xE5B9, the rules at
 * 0xBB89, the song at 0xB95A) between workBuffers[1] and data_021c5d24. */
void CopyWorkGameWinConditions(void) {
    CopyGameWinConditions(&gWorkCreation, target_021c5d24);
}

void CopyWorkGameRules(void) {
    CopyGameRules(&gWorkCreation, target_021c5d24);
}

void CopyWorkGameSong(void) {
    CopyGameSong(&gWorkCreation, target_021c5d24);
}
