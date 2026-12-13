/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PrepareSelectedEntryPanel ov002_021e2b00_usa_PrepareSelectedEntryPanel
#define gSaveManager target_021a2d24
#define SetUpShelfView target_021e97e8
#define SetEntryAnimation target_02011960
#define SetBgLayersVisibility_021ecc44 target_021ecc44
#define RestartControlAnimation target_0200f274
#define ResetMenuPanelLayout target_0204263c
#define SetControlVisibility target_0200ea20
#define IsSaveRecordMatch target_02040094
#define IsValidArchiveHeader target_0202da58
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
extern int gShopEntryMode;
extern u8 gSaveManager[];
extern MemberCallbackRecord gShopSteps[];
void SetUpShelfView(ShopScene *, int, int), SetEntryAnimation(MenuSprite *, int, int),
    SetBgLayersVisibility_021ecc44(ShopScene *, int), RestartControlAnimation(SceneList *, int),
    ResetMenuPanelLayout(ShopCase *), SetControlVisibility(SceneList *, int);
int IsSaveRecordMatch(Shelf *, int), IsValidArchiveHeader(u8 *);
}
/* The shelf's control flags: bit 7 SHOP_SHELF_SAVING. */
struct ShelfFlags {
  u8 rest : 7, saving : 1;
};

/* Shelf callback (Shelf.onLoadStart, SHOP_STEP_PREPARE_PANEL), unless the
 * shelf is saving: makes the chosen slot the shown entry, resets the panel
 * flags (SHOP_FLAG_04 and _ITEM_READY clear, SHOP_FLAG_10 set,
 * SHOP_FLAG2_PANEL_TOGGLED clear), waits 20 frames (panelDelay), refreshes
 * the action buttons, stops the music and hides BG layers; in entry mode 1
 * a slot matching the save record shows the panel's first page. When work
 * buffer 0 holds a creation (valid archive header at gSaveManager +
 * SAVE_RECORD_SIZE) the panel list restarts and runs
 * RefreshMenuPanelAndSetPos (gShopSteps[SHOP_STEP_PANEL_AND_SET_POS_B]) when done. Resets the item
 * panel and hides the stat list. */
extern "C" void PrepareSelectedEntryPanel(ShopScene *scene) {
  if (((ShelfFlags *)&scene->shelf.list.flags)->saving)
    return;
  scene->shownEntry = scene->shelf.selected;
  ((ShopFlagBits *)&scene->flags)->bit2 = 0;
  ((ShopFlagBits *)&scene->flags)->itemReady = 0;
  ((ShopFlag2Bits *)&scene->flags2)->panelToggled = 0;
  ((ShopFlagBits *)&scene->flags)->bit4 = 1;
  scene->panelDelay = 20;
  SetUpShelfView(scene, 0, ((ShopFlagBits *)&scene->flags)->bit2);
  if (gShopEntryMode == 1 &&
      IsSaveRecordMatch(&scene->shelf, scene->shelf.selected)) {
    ((ShopFlag2Bits *)&scene->flags2)->panelPage = 0;
    SetEntryAnimation(&scene->panelSprites[1], 0, 0);
  }
  scene->musicPlaying = 0;
  SetBgLayersVisibility_021ecc44(scene, 0);
  u8 *data = gSaveManager + 0x3000; /* SaveManager.workBuffers[0] */
  if (data && IsValidArchiveHeader(data)) {
    RestartControlAnimation(&scene->panelList, 1);
    MemberCallbackRecord p = gShopSteps[SHOP_STEP_PANEL_AND_SET_POS_B];
    p.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
    *(MemberCallbackRecord *)&scene->panelList.done = p;
  }
  ResetMenuPanelLayout(&scene->itemPanel);
  SetControlVisibility(&scene->statList, 0);
}
