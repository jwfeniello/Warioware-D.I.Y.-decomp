/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlayRankedItem ov002_021e39e4_usa_UpdateSelectedEntryStatus
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
#define ActivateButtonAndPlaySound target_02037bd4
#define StartClosingFade target_021e63c8
#define SetItemStatus target_0202a478
#define GetRankingEntry target_021eb42c
#define IsValidArchiveHeader target_0202da58
#define GetItemStatus target_0202a48c
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
extern int gShopShelfPage, gShopEntryTab, gShopSlot, gShopKind;
extern u8 gSaveManager[], gSaveManagerHigh[];
extern MemberCallbackRecord gShopSteps[];
void ActivateButtonAndPlaySound(ShopScene *, int, int, int, int),
    StartClosingFade(ShopScene *, MemberCallbackRecord, int),
    SetItemStatus(u8 *, int, int, int);
ShopRankEntry *GetRankingEntry(ShopScene *, int, int, int);
int IsValidArchiveHeader(u8 *), GetItemStatus(u8 *, int, int);
}

/* Press callback of the play button for a ranked item (steps 34 and 98):
 * presses it, and when the ranking entry at (gShopShelfPage, gShopEntryTab,
 * gShopSlot) exists and work buffer 0 holds a valid creation, starts the
 * closing transition into StartMenuSelectionDetail (play the item). A
 * built-in item (group 1) whose status in kind 0 is not 2 gets status 2 in
 * gShopKind, and the save is marked dirty (SaveManager.dirty at
 * gSaveManagerHigh + 0xB08). */
extern "C" void PlayRankedItem(ShopScene *scene, int button) {
  ActivateButtonAndPlaySound(scene, button, 0, 1, 0);
  ShopRankEntry *entry = GetRankingEntry(scene, gShopShelfPage, gShopEntryTab, gShopSlot);
  if (entry) {
    u8 *data = gSaveManager + 0x3000; /* SaveManager.workBuffers[0] */
    if (data && IsValidArchiveHeader(data)) {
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
