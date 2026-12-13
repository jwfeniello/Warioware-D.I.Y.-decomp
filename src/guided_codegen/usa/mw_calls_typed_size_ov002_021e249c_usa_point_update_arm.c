/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UnlockStage5 ov002_021e249c_usa_point_update
#define gNoCallback target_020bfc00
#define gSaveManagerHigh target_021cad24
#define SetControlVisibility target_0200ea20
#define RestartControlAnimation target_0200f274
#define SetEntryAnimation target_02011960
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#include "wwdiy/shop.h"
#include "wwdiy/save.h"
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gNoCallback;
/* gSaveManager + 0x2000: + 0xA82 is SaveRecord.menuEntryState. */
extern M2C_UNK target_021a4d24;
extern SaveManagerHigh gSaveManagerHigh;
extern M2C_UNK gShopSteps;
void SetControlVisibility();
void RestartControlAnimation();
void SetEntryAnimation();

/* Unlocks stage 5 when its announcement ends (done callback of its tile):
 * sets SaveRecord.menuEntryState[5] to 1 and the save dirty, shows the tile
 * and its mark, makes the stage available, and lets the text widget run 30
 * frames more, then StartFadeAndSetCursor_021e2a44 (gShopSteps[SHOP_STEP_FADE_AND_SET_CURSOR_C]). */
void UnlockStage5(ShopScene *scene, ShopControl *control) {
    M2C_FIELD(control, Copy2 *, 0xb4) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
    gSaveManagerHigh.dirty = 1;
    M2C_FIELD(&target_021a4d24, s8 *, 0xA82 + 5) = 1;
    SetEntryAnimation(&scene->stageTiles[5], 1, 0);
    SetControlVisibility(&scene->stageMarks[5], 1);
    scene->stageAvailable[5] = 1;
    RestartControlAnimation(&scene->textWidget, 0x1EU);
    {
        struct Point { s32 x, y; } point;
        point.x = M2C_FIELD(&gShopSteps, s32 *, SHOP_STEP_FADE_AND_SET_CURSOR_C * 8);
        point.y = M2C_FIELD(&gShopSteps, s32 *, SHOP_STEP_FADE_AND_SET_CURSOR_C * 8 + 4) - SCENE_CALLBACK_ADJUST;
        *(struct Point *)&scene->textWidget.done = point;
    }
}
