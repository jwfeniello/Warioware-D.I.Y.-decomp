/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowPendingNotice ov002_021e77a8_usa_ShowPendingMenuNotification
#define gSaveManager target_021a2d24
#define gTutorialScript target_021cc990
#define gMessageBank target_021a2760
#define gSaveMenuEntryState target_021a57a6
#define SetMessageWindowText target_02043ae4
#define IsTutorialScriptDone target_02034e88
#define GetMessageString target_0200c3cc
#define ShowTopFiveSales target_021e78b4
#define SetRecordFlagBit target_021dfe10
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
/* data_021cc990: the tutorial script control; data_021a4d24 =
 * gSaveManager + 0x2000 (+ 0xB2C is SaveRecord.flags). */
extern u8 gTutorialScript[], gMessageBank[], target_021a4d24[],
    gSaveManager[], gSaveMenuEntryState[];
void ShowTopFiveSales(ShopScene *), SetMessageWindowText(u8 *, u8 *),
    SetRecordFlagBit(u8 *, int, int);
int IsTutorialScriptDone(u8 *);
u8 *GetMessageString(u8 *, int);
}

/* Shows one pending notice in the message window (SceneBase.messageWindow,
 * scene + 0x23E8; nothing is drawn while a tutorial script runs). When the
 * daily ranking changed and has a first entry, clears
 * SHOP_FLAG_DAILY_CHANGED, draws the top five on the sub screen and says
 * "The newest sales rankings are in!". Otherwise the lowest set bit 2-8 of
 * SaveRecord.flags is a new arrival: it is cleared, for bits 2-6 the
 * character's stage (menuEntryState[bit - 2], stages 0-4) is unlocked if
 * it was locked, and the arrival's message is shown (SHOP_MSG_NEW_ARRIVAL
 * + bit - 2). */
extern "C" void ShowPendingNotice(ShopScene *scene) {
  if (((ShopFlagBits *)&scene->flags)->dailyChanged &&
      ((ShopFlagBits *)&scene->flags)->rankValid) {
    ((ShopFlagBits *)&scene->flags)->dailyChanged = 0;
    ShowTopFiveSales(scene);
    if (IsTutorialScriptDone(gTutorialScript))
      SetMessageWindowText(scene->base.messageWindow,
                                 GetMessageString(gMessageBank, SHOP_MSG_RANKINGS_IN));
    return;
  }
  {
    int bit = 2;
    int flags = *(int *)(target_021a4d24 + 0xb2c);
    int one = 1;
    for (; bit <= 8; bit++) {
      if (flags & (one << bit)) {
        int arrival = bit - 2;
        SetRecordFlagBit(gSaveManager, bit, 0);
        if (bit <= 6 && !gSaveMenuEntryState[arrival])
          gSaveMenuEntryState[arrival] = 1;
        if (IsTutorialScriptDone(gTutorialScript))
          SetMessageWindowText(scene->base.messageWindow,
                                     GetMessageString(gMessageBank,
                                                      arrival + SHOP_MSG_NEW_ARRIVAL));
        return;
      }
    }
  }
}
