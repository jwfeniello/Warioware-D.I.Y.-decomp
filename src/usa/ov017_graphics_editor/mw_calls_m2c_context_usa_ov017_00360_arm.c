/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsObjectEditLocked ov017_021ff7a4_usa_context
#define CopyMicrogameObjectData ov017_021ff720_usa_context
#define gEditLock target_021a2c24
#define gGraphicsMenuObject target_021a2c64
#define CopyMicrogameObjectAnimation target_0202faa0
#define ClearObjectAnimationEntry target_0203039c
#define gSaveManagerHigh target_021cad24
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/graphics_editor.h"

void CopyMicrogameObjectAnimation();
void ClearObjectAnimationEntry();
extern M2C_UNK target_021b5d24;
extern GraphicsAppState gSaveManagerHigh;
extern s32 gEditLock; /* edit lock: 0 none, 1 everything, else per object */
extern s32 gGraphicsMenuObject; /* object chosen on the object screen */
extern s32 target_021c5d24;

/* Per-object lock flags after the 15 0x88-byte object records at 0xB104. */
#define GAME_OBJECT_LOCKS 0xB8FC

/* Returns 1 when the object may not be edited: never when gEditLock
 * is 0, always when it is 1, otherwise by the object's lock flag. */
s32 IsObjectEditLocked(GraphicsObjectMenu *menu, s32 object) {
    if (gEditLock == 0) {
        return 0;
    }
    if (gEditLock == 1) {
        return 1;
    }
    if ((gSaveManagerHigh.game + object)[GAME_OBJECT_LOCKS] != 0) {
        return 1;
    }
    return 0;
}

/* Clears an animation of the chosen object in the game data at 021b5d24,
 * then copies the same animation of the same object into it from the game
 * data that target_021c5d24 holds. */
void CopyMicrogameObjectData(GraphicsObjectMenu *menu, s32 animation) {
    ClearObjectAnimationEntry((s32) &target_021b5d24, gGraphicsMenuObject, animation);
    CopyMicrogameObjectAnimation((s32) &target_021b5d24, target_021c5d24, gGraphicsMenuObject, gGraphicsMenuObject, animation, animation);
}
