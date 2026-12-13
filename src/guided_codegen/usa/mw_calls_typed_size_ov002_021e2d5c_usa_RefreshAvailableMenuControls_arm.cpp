/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshAvailableMenuControls ov002_021e2d5c_usa_RefreshAvailableMenuControls
#define SetAnimationActive target_0200ee2c
#define gSaveManager target_021a2d24
#define IsValidArchiveHeader target_0202da58
#define RefreshShelfButtons target_021ea33c
#define gSaveWorkBuffer target_021a5d24
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/shop.h"
/* The shelf's control flags: bit 7 SHOP_SHELF_SAVING. */
struct ShelfFlags {
  u8 other : 7, saving : 1;
};
extern "C" {
extern u8 gSaveManager[], gSaveWorkBuffer[];
extern int gShopOption, gShopEntryMode;
int IsValidArchiveHeader(u8 *);
void SetAnimationActive(MenuSprite *, int), RefreshShelfButtons(ShopScene *);
}

/* Shelf callback (Shelf.onLoaded, SHOP_STEP_AVAILABLE_CONTROLS),
 * unless the shelf is saving: sets SHOP_FLAG_ITEM_READY and SHOP_FLAG_10.
 * When work buffer 0 holds no creation (an empty slot),
 * secondaryActionButtons[1] is animated and unlocked for option 0,
 * [2] and [3] stop, and in entry mode 2 actionButtons[1] stops too.
 * Otherwise the action buttons are refreshed. */
extern "C" void RefreshAvailableMenuControls(ShopScene *scene) {
  if (((ShelfFlags *)&scene->shelf.list.flags)->saving)
    return;
  scene->flags |= SHOP_FLAG_ITEM_READY | SHOP_FLAG_10;
  u8 *data = gSaveManager + 0x3000; /* SaveManager.workBuffers[0] */
  if (!data || !IsValidArchiveHeader(data)) {
    if (!gShopOption) {
      SetAnimationActive(&scene->secondaryActionButtons[1], 1);
      scene->secondaryActionButtons[1].flags &= ~SCENE_CONTROL_LOCKED;
    }
    SetAnimationActive(&scene->secondaryActionButtons[2], 0);
    SetAnimationActive(&scene->secondaryActionButtons[3], 0);
    if (gShopEntryMode == 2)
      SetAnimationActive(&scene->actionButtons[1], 0);
  } else
    RefreshShelfButtons(scene);
}
