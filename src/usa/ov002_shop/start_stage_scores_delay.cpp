#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
extern u8 gShopSteps[];
}

/* Shows the score digits and the stage plate after a 10-frame delay: sets
 * scoreDelay to 10 and makes TickMenuEntryScoreDelay
 * (SHOP_STEP_SCORE_DELAY) the score list's step. The table entry is read
 * by byte offset, as the matched code was compiled. */
extern "C" void StartStageScoresDelay(ShopScene *scene) {
  scene->scoreDelay = 10;
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(gShopSteps + SHOP_STEP_SCORE_DELAY * 8);
    callback.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
    *(MemberCallbackRecord *)&scene->scoreList.step = callback;
  }
}
