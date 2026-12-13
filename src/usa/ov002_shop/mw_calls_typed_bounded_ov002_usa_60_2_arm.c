/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUpViewControls ov002_021e7088_usa_typed_bounded
#define SetMenuEntryAnimationState target_021eb1ec
#define FinishListAnimations target_021ea6d4
#define SetSceneTransitionMode target_021e8fe4
#define SetUpShopShelf target_021e72a0
#define SelectHomeOption target_021e7ba8
#define SelectBoothOption target_021e7d4c
#define SelectRankingBoothOption target_021e7f88
#define OpenSalesRanking target_021e812c
#define OpenStageMenu target_021e907c
#define SetUpShelfView target_021e97e8
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern u8 target_021a2bdc[];   /* gShopBooth */
extern u8 target_021a2be0[];   /* gShopOption */
extern u8 target_021a2c7c[];   /* gShopShelfPage */
extern u8 target_021a2cc0[];   /* gShopEntryTab */
extern u8 target_021a2cc4[];   /* gShopSlot */
extern void SetUpShopShelf();
extern void SelectHomeOption();
extern void SelectBoothOption();
extern void SelectRankingBoothOption();
extern void OpenSalesRanking();
extern void SetSceneTransitionMode();
extern void OpenStageMenu();
extern void SetUpShelfView();
extern void FinishListAnimations();
extern void SetMenuEntryAnimationState();

/* Sets up the controls of view `view` (enum ShopView) from the kept
 * globals and ends their animations: 1 the home options (gShopBooth),
 * 2 a booth's options (gShopOption), 3 booth 3's option, 4 the shelf, 5
 * the sales ranking (gShopShelfPage, gShopEntryTab, gShopSlot), 6 view 6
 * (SetSceneTransitionMode), 7 the stage menu (gShopSlot). Views 2, 3, 5,
 * 6 and 7 first call SetMenuEntryAnimationState(1, 1). Other views do
 * nothing. The globals are read through byte arrays as the matched code
 * was written. */
void  SetUpViewControls(ShopScene *scene, unsigned int view)
{
  switch ( view )
  {
    case SHOP_VIEW_HOME_OPEN:
      SelectHomeOption(scene, (*(u32 *)target_021a2bdc), 1);
      FinishListAnimations(scene, &scene->pairList);
      break;
    case SHOP_VIEW_BOOTH:
      SetMenuEntryAnimationState(scene, 1, 1);
      SelectBoothOption(scene, (*(u32 *)target_021a2be0), 1);
      FinishListAnimations(scene, &scene->actionList);
      break;
    case SHOP_VIEW_FOURTH_BOOTH:
      SetMenuEntryAnimationState(scene, 1, 1);
      SelectRankingBoothOption(scene, (*(u32 *)target_021a2be0), 1);
      FinishListAnimations(scene, &scene->actionList);
      break;
    case SHOP_VIEW_SHELF:
      SetUpShopShelf(scene, 0, 0, 0);
      SetUpShelfView(scene, 1, 1);
      FinishListAnimations(scene, &scene->secondaryActionList);
      break;
    case SHOP_VIEW_RANKING:
      SetMenuEntryAnimationState(scene, 1, 1);
      OpenSalesRanking(scene, (*(u32 *)target_021a2c7c), (*(u32 *)target_021a2cc0), (*(u32 *)target_021a2cc4));
      break;
    case SHOP_VIEW_6:
      SetMenuEntryAnimationState(scene, 1, 1);
      SetSceneTransitionMode(scene, (*(u32 *)target_021a2c7c));
      break;
    case SHOP_VIEW_STAGES:
      SetMenuEntryAnimationState(scene, 1, 1);
      OpenStageMenu(scene, (*(u32 *)target_021a2cc4));
      break;
    default:
      return;
  }
}
