/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ChooseShelfItem ov002_021e44d4_usa_ChooseMenuEntryCursorCallback
#define StartClosingFade target_021e63c8
#define gSaveManager target_021a2d24
#define IsValidArchiveHeader target_0202da58
#define CanUseSelectedMenuEntry target_021ec65c
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
extern u8 gSaveManager[];
extern int gShopKind, gShopEntryBooth, gShopShelfPage, gShopSlot;
extern MemberCallbackRecord gShopSteps[];
int IsValidArchiveHeader(u8 *), CanUseSelectedMenuEntry(ShopScene *);
void ActivateButtonAndPlaySound(ShopScene *, int, int, int, int),
    StartClosingFade(ShopScene *, MemberCallbackRecord, int);
}

/* Press callback of the shelf's choose button (step 146), probably used
 * when a screen opens the shop to pick an item (the "Select the ... you
 * want to import" messages): when work buffer 0 holds a valid creation that
 * may be used, presses the button, keeps the shelf's page and slot in
 * gShopShelfPage and gShopSlot, and starts the closing transition: into
 * SaveAndCloseScene (SHOP_STEP_EDIT_RECORD_MUSIC, scene mode 0x11, the
 * record's music editor) for a record when gShopEntryBooth is 0, else into
 * SaveAndReleaseScene (back to the screen that opened the shop). */
extern "C" void ChooseShelfItem(ShopScene *scene, int button) {
  u8 *data = gSaveManager + 0x3000; /* SaveManager.workBuffers[0] */
  if (data && IsValidArchiveHeader(data) && CanUseSelectedMenuEntry(scene)) {
    ActivateButtonAndPlaySound(scene, button, 0, 1, 0);
    gShopShelfPage = scene->shelf.page;
    gShopSlot = scene->shelf.selected;
    if (gShopEntryBooth == 0 && gShopKind == 1) {
      MemberCallbackRecord p = gShopSteps[SHOP_STEP_EDIT_RECORD_MUSIC];
      p.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
      StartClosingFade(scene, p, 0);
    } else {
      MemberCallbackRecord p = gShopSteps[SHOP_STEP_RELEASE_C];
      p.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
      StartClosingFade(scene, p, 0);
    }
  }
}
