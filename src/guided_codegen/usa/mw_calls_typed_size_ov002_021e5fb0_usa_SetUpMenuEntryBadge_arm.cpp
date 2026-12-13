/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowStagePlate ov002_021e5fb0_usa_SetUpMenuEntryBadge
#define SetControlVisibility target_0200ea20
#define SlideCaseIn target_02042694
#define GetThemeStageIndex target_021ec6dc
#define LoadViewBackgrounds target_021e69a8
#define DrawStagePlate target_021de5a8
#define SetEntryAnimation target_02011960
#define ShowStageScorePanel target_021eafa8
#define gScreens target_020c94f4
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
extern int gShopSlot;
extern MemberCallbackRecord gShopSteps[];
extern u8 gSaveStageThemes[];
void LoadViewBackgrounds(ShopScene *, int, int, int),
    DrawStagePlate(ShopStagePlate *, int), SetControlVisibility(void *, int),
    SlideCaseIn(ShopStagePlate *), SetEntryAnimation(MenuSprite *, int, int),
    ShowStageScorePanel(ShopScene *, int);
int GetThemeStageIndex(ShopScene *, int);
}

/* Shows the stage plate for the selected stage (TickMenuEntryScoreDelay):
 * sets the sub screen's words 0xE4 and 0xEC (255, 256) and BG1's y scroll
 * (-32), clears word 0x114, loads view 7's sub-screen backgrounds, draws
 * stage gShopSlot on the plate and starts its SlideCaseIn
 * with SetBgScrollOffsetAndClearCallbacks (SHOP_STEP_PLATE_SHOWN) as its
 * callback. For a Shuffle stage plateSprites[2] shows the stage's theme;
 * otherwise it is hidden. The score digits are shown unless they are
 * already; SHOP_FLAG_20 and SHOP_FLAG_BADGE_SHOWN are cleared. */
extern "C" void ShowStagePlate(ShopScene *scene) {
  SHOP_SCREEN_WORD(0x20C) = 255;
  SHOP_SCREEN_WORD(0x214) = 256;
  gScreens[SCREEN_SUB].bgScroll[1][1] = -32;
  SHOP_SCREEN_WORD(0x23C) = 0;
  LoadViewBackgrounds(scene, 7, 1, 0);
  DrawStagePlate(&scene->stagePlate, gShopSlot);
  SetControlVisibility(&scene->stagePlate, 1);
  SlideCaseIn(&scene->stagePlate);
  MemberCallbackRecord p = gShopSteps[SHOP_STEP_PLATE_SHOWN];
  p.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  *(MemberCallbackRecord *)&scene->stagePlate.base.callback = p;
  int isThemeStage = GetThemeStageIndex(scene, gShopSlot) != -1;
  if (isThemeStage) {
    SetEntryAnimation(&scene->plateSprites[2], 0,
                      gSaveStageThemes[GetThemeStageIndex(scene, gShopSlot)]);
    SetControlVisibility(&scene->plateSprites[2], 1);
  } else
    SetControlVisibility(&scene->plateSprites[2], 0);
  if (!((ShopFlagBits *)&scene->flags)->statsShown)
    ShowStageScorePanel(scene, 1);
  ((ShopFlagBits *)&scene->flags)->bit5 = 0;
  ((ShopFlagBits *)&scene->flags)->badgeShown = 0;
}
