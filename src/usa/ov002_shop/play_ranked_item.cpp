#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
extern int gShopShelfPage, gShopEntryTab, gShopSlot, gShopKind;
extern u8 gSaveManager[], gSaveManagerHigh[];
extern MemberCallbackRecord gShopSteps[];
void ShowButtonStateAndPlaySound(ShopScene *, int, int, int, int),
    StartClosingFade(ShopScene *, MemberCallbackRecord, int),
    SetItemStatus(u8 *, int, int, int);
ShopRankEntry *GetRankingEntry(ShopScene *, int, int, int);
int IsCreationHeaderValid(u8 *), GetItemStatus(u8 *, int, int);
}

/* Press callback of the play button for a ranked item (steps 34 and 98):
 * presses it, and when the ranking entry at (gShopShelfPage, gShopEntryTab,
 * gShopSlot) exists and work buffer 0 holds a valid creation, starts the
 * closing transition into StartMenuSelectionDetail (play the item). A
 * built-in item (group 1) whose status in kind 0 is not 2 gets status 2 in
 * gShopKind, and the save is marked dirty (SaveManager.dirty at
 * gSaveManagerHigh + 0xB08). */
extern "C" void PlayRankedItem(ShopScene *scene, int button) {
  ShowButtonStateAndPlaySound(scene, button, 0, 1, 0);
  ShopRankEntry *entry = GetRankingEntry(scene, gShopShelfPage, gShopEntryTab, gShopSlot);
  if (entry) {
    u8 *data = gSaveManager + 0x3000; /* SaveManager.workBuffers[0] */
    if (data && IsCreationHeaderValid(data)) {
      MemberCallbackRecord p = gShopSteps[SHOP_STEP_PLAY_ITEM_B];
      p.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
      StartClosingFade(scene, p, 0);
      u8 *save = gSaveManager;
      if (entry->group == 1 && GetItemStatus(save, 0, entry->index) != 2) {
        SetItemStatus(save, gShopKind, entry->index, 2);
        gSaveManagerHigh[0xb08] = 1;
      }
    }
  }
}
