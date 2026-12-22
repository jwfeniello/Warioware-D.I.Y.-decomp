typedef unsigned char u8;
#include "wwdiy/shop.h"
#include "wwdiy/save.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_graphics.h"

extern "C" {
extern SaveManager gSaveManager;
extern int gShopOption, gShopEntryMode;
int CanUseSelectedMenuEntry(ShopScene *), IsCurrentEntryFlagSet(ShopScene *),
    IsShelfEntryInExtraSlot(Shelf *);
}

/* Enables the shelf's buttons for the creation in work buffer 0 (each
 * disabled one is locked): secondaryActionButtons[1] always (for
 * gShopOption 0), [2] when the creation is valid, CanUseSelectedMenuEntry
 * and IsCurrentEntryFlagSet, [3] when it is valid; actionButtons[1] in
 * entry mode 2 when it is valid and CanUseSelectedMenuEntry, in entry
 * mode 1 when the shelf differs from its default
 * (IsShelfEntryInExtraSlot). */
extern "C" void RefreshShelfButtons(ShopScene *scene) {
  u8 *data = gSaveManager.workBuffers[0];
  int available = data != 0;
  if (available)
    available = IsCreationHeaderValid(data);
  if (available)
    available = CanUseSelectedMenuEntry(scene);
  if (available)
    available = IsCurrentEntryFlagSet(scene);
  int loaded = 0;
  if (data && IsCreationHeaderValid(data))
    loaded = 1;
  int usable = 0;
  if (data && IsCreationHeaderValid(data) && CanUseSelectedMenuEntry(scene))
    usable = 1;
  int changed = !IsShelfEntryInExtraSlot(&scene->shelf);
  if (gShopOption == 0) {
    SetMotionReverse(&scene->secondaryActionButtons[1], 1);
    MENU_CONTROL_BITS(&scene->secondaryActionButtons[1])->locked = !(1);
  }
  SetMotionReverse(&scene->secondaryActionButtons[2], available);
  MENU_CONTROL_BITS(&scene->secondaryActionButtons[2])->locked = !(available);
  SetMotionReverse(&scene->secondaryActionButtons[3], loaded);
  MENU_CONTROL_BITS(&scene->secondaryActionButtons[3])->locked = !(loaded);
  if (gShopEntryMode == 2) {
    SetMotionReverse(&scene->actionButtons[1], usable);
    MENU_CONTROL_BITS(&scene->actionButtons[1])->locked = !(usable);
  }
  if (gShopEntryMode == 1) {
    SetMotionReverse(&scene->actionButtons[1], changed);
    MENU_CONTROL_BITS(&scene->actionButtons[1])->locked = !(changed);
  }
}
