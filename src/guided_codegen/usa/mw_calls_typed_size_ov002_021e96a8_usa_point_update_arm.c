/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowStageDetail ov002_021e96a8_usa_point_update
#define StartStagePlateAnimation target_021e5e4c
#define StartStageScoresDelay target_021e65b4
#define SetControlVisibility target_0200ea20
#define RestartControlAnimation target_0200f274
#define ResetMenuPanelLayout target_0204263c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern u8 gShopSteps[];
extern s32 gShopSlot;
void SetControlVisibility(void *, s32);
void RestartControlAnimation(void *, u16);
void ResetMenuPanelLayout(void *);
void StartStagePlateAnimation(ShopScene *, s32);
void StartStageScoresDelay(ShopScene *);

/* Shows the detail of stage gShopSlot. For a stage (0-21): when flags bit 7
 * is clear (probably the panel is not open yet) StartStageScoresDelay
 * starts it; otherwise StartStagePlateAnimation(1) and the stage list
 * runs ShowEntryBadgeAndScore (gShopSteps[9]) after one frame. Then the
 * stage plate is reset and the score digits hidden. With no stage it
 * closes the panel (StartStagePlateAnimation(0)) when bit 7 is set. */
void ShowStageDetail(ShopScene *scene) {
    if ((gShopSlot >= 0) && (gShopSlot < SHOP_STAGES)) {
        if (SHOP_FLAG_BITS(scene)->statsShown == 0) {
            StartStageScoresDelay(scene);
        } else {
            StartStagePlateAnimation(scene, 1);
            RestartControlAnimation(&scene->stageList, 1U);
            {
                /* gShopSteps[SHOP_STEP_BADGE_AND_SCORE] with the stored
                 * adjustment. */
                struct Point { s32 x, y; } point;
                point.x = *(s32 *)(gShopSteps + SHOP_STEP_BADGE_AND_SCORE * 8);
                point.y = *(s32 *)(gShopSteps + SHOP_STEP_BADGE_AND_SCORE * 8 + 4) - SCENE_CALLBACK_ADJUST;
                *(struct Point *)&scene->stageList.done = point;
            }
        }
        ResetMenuPanelLayout(&scene->stagePlate);
        SetControlVisibility(&scene->scoreList, 0);
        return;
    }
    if (SHOP_FLAG_BITS(scene)->statsShown != 0) {
        StartStagePlateAnimation(scene, 0);
    }
}
