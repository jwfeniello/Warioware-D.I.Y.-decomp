/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowStageScorePanel ov002_021eafa8_usa_ShowEntryScoreDigits
#define gNoCallback target_020bfc00
#define gShopScoreDigitSlots target_021ed2ac
#define gSaveManager target_021a2d24
#define SetControlVisibility target_0200ea20
#define AnimateEntryScoreWidget target_021e65f4
#define ClampInt_021eaaec target_021eaaec
#define DisplayMenuNumber target_021eb0c8
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/shop.h"
#include "wwdiy/save.h"

/* Three digit-sprite indexes. */
struct Slots {
  int slot[3];
};
extern "C" {
extern MemberCallbackRecord gNoCallback;
/* data_ov002_021ed2ac {1, 4, 7}: the first scoreDigits sprite of each of
 * the three scores. */
extern Slots gShopScoreDigitSlots;
extern int gShopEntryMode, gShopSlot;
extern SaveRecord gSaveManager;
void SetControlVisibility(SceneList *, int), AnimateEntryScoreWidget(ShopScene *, SceneList *, int),
    ClampInt_021eaaec(int *, int, int), DisplayMenuNumber(ShopScene *, MenuSprite *, int, int);
}

/* Shows (`show`) or hides the score panel of the stage menu: clears the
 * score list's step, in entry mode 0 shows the list and animates it in or
 * out; when shown, draws the three best scores of stage gShopSlot
 * (SaveRecord.menuEntryScores, clamped to 0-999) with three digits each
 * from scoreDigits[1], [4] and [7], and sets flags bit 7
 * (SHOP_FLAG_STATS_SHOWN); otherwise clears it. */
extern "C" void ShowStageScorePanel(ShopScene *scene, int show) {
  *(MemberCallbackRecord *)&scene->scoreList.step = gNoCallback;
  if (!gShopEntryMode) {
    SetControlVisibility(&scene->scoreList, 1);
    AnimateEntryScoreWidget(scene, &scene->scoreList, show);
  }
  if (show) {
    SaveRecord *save = &gSaveManager;
    Slots slots = gShopScoreDigitSlots;
    for (int i = 0; i < MENU_ENTRY_SCORES; i++) {
      int value = save->menuEntryScores[gShopSlot][i];
      ClampInt_021eaaec(&value, 0, 999);
      DisplayMenuNumber(scene, &scene->scoreDigits[slots.slot[i]], 3, value);
    }
    scene->flags |= SHOP_FLAG_STATS_SHOWN;
  } else
    scene->flags &= ~SHOP_FLAG_STATS_SHOWN;
}
