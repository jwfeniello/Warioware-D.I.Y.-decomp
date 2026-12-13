/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartStagePlateAnimation ov002_021e5e4c_usa_SetEntryDetailPanelCallback
#define ShowStageScorePanel target_021eafa8
#define SlideCaseOut target_02042710
#define gNoCallback target_020bfc00
#define SetControlVisibility target_0200ea20
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
extern MemberCallbackRecord gNoCallback, gShopSteps[];
void ShowStageScorePanel(ShopScene *, int), SetControlVisibility(ShopStagePlate *, int),
    SlideCaseOut(ShopStagePlate *);
}

/* Starts or retargets the stage plate's SlideCaseOut
 * (callers: 0x021e96a8 and InitEntryDetailPanel, step 32, in the stage
 * view).
 * While SHOP_FLAG_20 is set (the animation runs already) it only hides the
 * score digits (or stops their delay step when they are not shown) and
 * changes the plate's callback; otherwise it shows the plate, starts the
 * animation, hides the score digits, sets SHOP_FLAG_20 and clears
 * SHOP_FLAG_BADGE_SHOWN. The callback is InitControlAndSetCallback65B4
 * (the scores follow after a delay) when `withScores` is set, else
 * UpdateAndResetGlobal_021e556c. */
extern "C" void StartStagePlateAnimation(ShopScene *scene, int withScores) {
  MemberCallbackRecord a, b, a2, b2, callback, callback2;
  if (((ShopFlagBits *)&scene->flags)->bit5) {
    if (((ShopFlagBits *)&scene->flags)->statsShown)
      ShowStageScorePanel(scene, 0);
    else
      *(MemberCallbackRecord *)&scene->scoreList.step = gNoCallback;
    if (withScores) {
      a = gShopSteps[SHOP_STEP_START_SCORE_DELAY_B];
      a.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
      callback = a;
    } else {
      b = gShopSteps[SHOP_STEP_RESET_GLOBAL_556C_B];
      b.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
      callback = b;
    }
    *(MemberCallbackRecord *)&scene->stagePlate.base.callback = callback;
  } else {
    SetControlVisibility(&scene->stagePlate, 1);
    SlideCaseOut(&scene->stagePlate);
    if (withScores) {
      a2 = gShopSteps[SHOP_STEP_START_SCORE_DELAY];
      a2.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
      callback2 = a2;
    } else {
      b2 = gShopSteps[SHOP_STEP_RESET_GLOBAL_556C];
      b2.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
      callback2 = b2;
    }
    *(MemberCallbackRecord *)&scene->stagePlate.base.callback = callback2;
    ShowStageScorePanel(scene, 0);
    scene->flags |= SHOP_FLAG_20;
    scene->flags &= ~SHOP_FLAG_BADGE_SHOWN;
  }
}
