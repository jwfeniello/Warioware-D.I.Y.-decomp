/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectStage ov002_021e9494_usa_UpdateSelectedEntryActions
#define SetMotionReverse target_0200ee2c
#define SetControlVisibility target_0200ea20
#define HasNonEmptyShopSlotEntry target_021e97a4
#define IsValidSlotIndex target_021de4e0
#define GetThemeStageIndex target_021ec6dc
#define gMessageBank target_021a2760
#define MoveDisplayObjectToObject target_0200f144
#define SetEntryAnimation target_02011960
#define SetHelpTextAndRestart target_020176ac
#define ShowStageDetail target_021e96a8
#define GetMessageString target_0200c3cc
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
extern int gShopSlot;
extern u8 gMessageBank[];
void SetControlVisibility(MenuSprite *, int), MoveDisplayObjectToObject(MenuSprite *, MenuSprite *, int, int),
    SetEntryAnimation(MenuSprite *, int, int), SetMotionReverse(MenuSprite *, int),
    SetHelpTextAndRestart(u8 *, int), ShowStageDetail(ShopScene *);
int HasNonEmptyShopSlotEntry(ShopScene *, int), IsValidSlotIndex(int),
    GetThemeStageIndex(ShopScene *, int), GetMessageString(u8 *, int);
}

/* Selects stage `stage` of the stage menu (gShopSlot). For 0-21: slides
 * the cursor (stageTiles[22]) onto its tile over 8 frames, with animation
 * 0 for stages 0-4 and 9-13 and 1 for the others; secondaryActionButtons[1]
 * is enabled when HasNonEmptyShopSlotEntry and not IsValidSlotIndex
 * (probably: the stage has scores), [2] when stages 18-21 exist and
 * GetThemeStageIndex finds the stage (probably the theme button of the
 * D.I.Y. stages; message 92 "You can now change the Shuffle stage theme"),
 * [3] always; a disabled button is locked. The stage's description
 * (SHOP_MSG_STAGE_TEXT + stage) goes to the scene base at 0x22E4.
 * Otherwise the cursor is hidden and the three buttons stopped. Then the
 * detail panel is redrawn. */
extern "C" void SelectStage(ShopScene *scene, int stage) {
  gShopSlot = stage;
  if (stage >= 0 && stage < SHOP_STAGES) {
    SetControlVisibility(&scene->stageTiles[SHOP_STAGE_CURSOR], 1);
    MoveDisplayObjectToObject(&scene->stageTiles[SHOP_STAGE_CURSOR], &scene->stageTiles[gShopSlot], 8, 4);
    int id = gShopSlot;
    int character = (id >= 0 && id <= 4) || (id >= SHOP_STAGE_ROWS_FIRST && id <= SHOP_STAGE_ROWS_LAST);
    SetEntryAnimation(&scene->stageTiles[SHOP_STAGE_CURSOR], 0, !character);
    int active = HasNonEmptyShopSlotEntry(scene, gShopSlot);
    if (active)
      active = !IsValidSlotIndex(gShopSlot);
    int theme = SHOP_FLAG2_BITS(scene)->lastStages;
    if (theme)
      theme = GetThemeStageIndex(scene, gShopSlot) != -1;
    SetMotionReverse(&scene->secondaryActionButtons[1], active);
    MENU_CONTROL_BITS(&scene->secondaryActionButtons[1])->locked = !active;
    SetMotionReverse(&scene->secondaryActionButtons[2], theme);
    MENU_CONTROL_BITS(&scene->secondaryActionButtons[2])->locked = !theme;
    SetMotionReverse(&scene->secondaryActionButtons[3], 1);
    MENU_CONTROL_BITS(&scene->secondaryActionButtons[3])->locked = 0;
    SetHelpTextAndRestart(scene->base.helpText, GetMessageString(gMessageBank, gShopSlot + SHOP_MSG_STAGE_TEXT));
  } else {
    SetControlVisibility(&scene->stageTiles[SHOP_STAGE_CURSOR], 0);
    SetMotionReverse(&scene->secondaryActionButtons[3], 0);
    SetMotionReverse(&scene->secondaryActionButtons[1], 0);
    SetMotionReverse(&scene->secondaryActionButtons[2], 0);
  }
  ShowStageDetail(scene);
}
