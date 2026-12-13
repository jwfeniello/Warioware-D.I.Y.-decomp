/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartStatRowsDelay ov002_021e6574_usa_SetControlCallback
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
extern u8 gShopSteps[];
}

/* Shows the stat rows after a 10-frame delay: sets scoreDelay to 10 and
 * makes TickMenuEntryBadgeDelay (SHOP_STEP_STAT_DELAY) the stat list's
 * step. The table entry is read by byte offset, as the matched code was
 * compiled. */
extern "C" void StartStatRowsDelay(ShopScene *scene) {
  scene->scoreDelay = 10;
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(gShopSteps + SHOP_STEP_STAT_DELAY * 8);
    callback.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
    *(MemberCallbackRecord *)&scene->statList.step = callback;
  }
}
