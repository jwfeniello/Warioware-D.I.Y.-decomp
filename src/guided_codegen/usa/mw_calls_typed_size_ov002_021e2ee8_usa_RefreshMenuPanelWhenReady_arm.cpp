/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshMenuPanelWhenReady ov002_021e2ee8_usa_RefreshMenuPanelWhenReady
#define SetAnimationActive target_0200ee2c
#define gSaveManager target_021a2d24
#define gNoCallback target_020bfc00
#define StartPreviewMusic target_021ec7e4
#define CopyRecordPreviewTiles target_02042790
#define IsSaveRecordMatch target_02040094
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
extern u8 gSaveManager[];
extern int gShopKind;
extern MemberCallbackRecord gNoCallback;
extern u8 target_021a2b68;
extern int gShopEntryMode;
void StartPreviewMusic(ShopScene *), CopyRecordPreviewTiles(ShopCase *, u8 *),
    SetAnimationActive(MenuSprite *, int);
int IsSaveRecordMatch(Shelf *, int);
}

/* Step (gShopSteps[SHOP_STEP_PANEL_WHEN_READY]) that waits until panelDelay has counted down to
 * 0, the item is ready (SHOP_FLAG_ITEM_READY) and the item panel is ready,
 * then stops: loads the music timing (when data_021a2b68 is set and the
 * panel was not toggled), and in the game booth copies the creation's
 * preview tiles from work buffer 0 into the item panel and animates
 * panelSprites[1] (in entry mode 1 only for a slot that does not match the
 * save record). */
extern "C" void RefreshMenuPanelWhenReady(ShopScene *scene,
                                                             u8 *control) {
  int count = scene->panelDelay;
  if (count || !((ShopFlagBits *)&scene->flags)->itemReady || !scene->itemPanel.ready) {
    if (count)
      --scene->panelDelay;
    return;
  }
  *(MemberCallbackRecord *)(control + 92) = gNoCallback; /* step */
  if (target_021a2b68 && !((ShopFlag2Bits *)&scene->flags2)->panelToggled)
    StartPreviewMusic(scene);
  if (gShopKind == 0) {
    CopyRecordPreviewTiles(&scene->itemPanel, gSaveManager + 0x3000); /* workBuffers[0] */
    if (gShopEntryMode == 1)
      SetAnimationActive(
          &scene->panelSprites[1],
          !IsSaveRecordMatch(&scene->shelf, scene->shelf.selected));
    else
      SetAnimationActive(&scene->panelSprites[1], 1);
  }
}
