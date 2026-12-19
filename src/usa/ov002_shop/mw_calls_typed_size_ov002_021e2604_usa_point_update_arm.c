/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UnlockStage6 ov002_021e2604_usa_point_update
#define gNoCallback target_020bfc00
#define gSaveManagerHigh target_021cad24
#define SetControlVisibility target_0200ea20
#define StartMotionDelay target_0200f274
#define SetEntryAnimation target_02011960
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/shop.h"
#include "wwdiy/save.h"

extern SceneCallback gNoCallback;
extern u8 target_021a4d24[];      /* gSaveRecord2000 (wwdiy/save.h) */
#define SAVE_STAGE_STATE (target_021a4d24 + 0xA82)   /* SaveRecord.stageState */
extern SaveManagerHigh gSaveManagerHigh;
extern SceneCallback gShopSteps[];
void SetControlVisibility();
void StartMotionDelay();
void SetEntryAnimation();

/* Unlocks stage 6 when its announcement ends (done callback of its tile):
 * sets SaveRecord.stageState[6] to 1 and the save dirty, shows the tile
 * and its mark, makes the stage available, and lets the text widget run 30
 * frames more, then CloseUnlockAnnouncement
 * (SHOP_STEP_FADE_AND_SET_CURSOR_B). */
void UnlockStage6(ShopScene *scene, ShopControl *control) {
    control->done = gNoCallback;
    gSaveManagerHigh.dirty = 1;
    SAVE_STAGE_STATE[6] = 1;
    SetEntryAnimation(&scene->stageTiles[6], 1, 0);
    SetControlVisibility(&scene->stageMarks[6], 1);
    scene->stageAvailable[6] = 1;
    StartMotionDelay(&scene->textWidget, 30);
    {
        SceneCallback step = gShopSteps[SHOP_STEP_FADE_AND_SET_CURSOR_B];
        step.adjust -= SCENE_CALLBACK_ADJUST;
        scene->textWidget.done = step;
    }
}
