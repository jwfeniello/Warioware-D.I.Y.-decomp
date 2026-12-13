/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshShelfButtons ov002_021ea33c_usa_RefreshEntryActionVisibility
#define SetAnimationActive target_0200ee2c
#define CanUseSelectedMenuEntry target_021ec65c
#define IsValidArchiveHeader target_0202da58
#define IsCurrentEntryFlagSet target_021ec6a8
#define IsSaveRecordMatchDefault target_02040060
#define gSaveManager target_021a2d24
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/shop.h"
#include "wwdiy/save.h"

extern "C" {
extern SaveManager gSaveManager;
extern int gShopOption, gShopEntryMode;
int IsValidArchiveHeader(u8 *), CanUseSelectedMenuEntry(ShopScene *), IsCurrentEntryFlagSet(ShopScene *),
    IsSaveRecordMatchDefault(Shelf *);
void SetAnimationActive(MenuSprite *, int);
}

/* Enables the shelf's buttons for the creation in work buffer 0 (each
 * disabled one is locked): secondaryActionButtons[1] always (for
 * gShopOption 0), [2] when the creation is valid, CanUseSelectedMenuEntry
 * and IsCurrentEntryFlagSet, [3] when it is valid; actionButtons[1] in
 * entry mode 2 when it is valid and CanUseSelectedMenuEntry, in entry
 * mode 1 when the shelf differs from its default
 * (IsSaveRecordMatchDefault). */
extern "C" void RefreshShelfButtons(ShopScene *scene) {
  u8 *data = gSaveManager.workBuffers[0];
  int available = data != 0;
  if (available)
    available = IsValidArchiveHeader(data);
  if (available)
    available = CanUseSelectedMenuEntry(scene);
  if (available)
    available = IsCurrentEntryFlagSet(scene);
  int loaded = 0;
  if (data && IsValidArchiveHeader(data))
    loaded = 1;
  int usable = 0;
  if (data && IsValidArchiveHeader(data) && CanUseSelectedMenuEntry(scene))
    usable = 1;
  int changed = !IsSaveRecordMatchDefault(&scene->shelf);
  if (gShopOption == 0) {
    SetAnimationActive(&scene->secondaryActionButtons[1], 1);
    MENU_CONTROL_BITS(&scene->secondaryActionButtons[1])->locked = !(1);
  }
  SetAnimationActive(&scene->secondaryActionButtons[2], available);
  MENU_CONTROL_BITS(&scene->secondaryActionButtons[2])->locked = !(available);
  SetAnimationActive(&scene->secondaryActionButtons[3], loaded);
  MENU_CONTROL_BITS(&scene->secondaryActionButtons[3])->locked = !(loaded);
  if (gShopEntryMode == 2) {
    SetAnimationActive(&scene->actionButtons[1], usable);
    MENU_CONTROL_BITS(&scene->actionButtons[1])->locked = !(usable);
  }
  if (gShopEntryMode == 1) {
    SetAnimationActive(&scene->actionButtons[1], changed);
    MENU_CONTROL_BITS(&scene->actionButtons[1])->locked = !(changed);
  }
}
