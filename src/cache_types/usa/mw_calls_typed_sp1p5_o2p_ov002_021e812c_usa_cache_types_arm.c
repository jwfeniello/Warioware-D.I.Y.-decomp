/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenSalesRanking ov002_021e812c_usa_cache_types
#define SetControlVisibility target_0200ea20
#define MoveControlToControl target_0200ef78
#define LoadRankingNames target_021eb9d4
#define SortMenuEntriesByScore target_021eb5e4
#define gMessageBank target_021a2760
#define IsTutorialScriptDone target_02034e88
#define GetMessageString target_0200c3cc
#define SeekControlAnimationToEnd target_0200e360
#define UpdateAnimationTimer target_0200d814
#define SetAnimationActive target_0200ee2c
#define SetEntryAnimation target_02011960
#define LoadMenuBackgroundResources target_02040bd0
#define SetCaseKind target_020422a8
#define SetMessageWindowText target_02043ae4
#define SetMenuPanelControlsVisibility target_021e751c
#define RefreshRankingTabs target_021e832c
#define DrawSalesRanking target_021e8550
#define FinishListAnimations target_021ea6d4
/* NAMES END */
typedef int s32;
typedef signed char s8;
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern u8 gTutorialScript[];
extern u8 gMessageBank[];
extern s32 gShopShelfPage;
extern s32 gShopEntryTab;
extern s32 gShopSlot;
s32 IsTutorialScriptDone(void *);
s32 LoadRankingNames(ShopScene *);
s8 *GetMessageString(u8 *, s32);
void SeekControlAnimationToEnd(void *);
void UpdateAnimationTimer(void *);
void SetControlVisibility(void *, s32);
void SetAnimationActive(void *, s32);
void MoveControlToControl(void *, void *);
void SetEntryAnimation(void *, s32, s32);
void LoadMenuBackgroundResources(void *);
void SetCaseKind(void *, s32);
void SetMessageWindowText(void *, s32);
void SetMenuPanelControlsVisibility(ShopScene *);
void RefreshRankingTabs(ShopScene *, s32);
void DrawSalesRanking(ShopScene *);
void FinishListAnimations(ShopScene *, void *);
void SortMenuEntriesByScore(ShopScene *, void *, s32);

/* Opens the sales ranking (booth 3): selects list `list` (gShopShelfPage,
 * enum ShopRankingList), period `period` (gShopEntryTab, enum
 * ShopRankingPeriod) and rank `rank` (gShopSlot), shows the ranking's
 * lists, moves the list marker (tabSprites[6]) onto tabSprites[list], the
 * period marker (tabSprites[7]) onto tabSprites[3 + period] and the cursor
 * (entrySprites[20]) onto entrySprites[rank], ranks the saved scores again
 * until LoadRankingNames has nothing left to load, then draws the
 * tabs and the ranking. Once the tutorial script is done it shows "Top 10
 * sales ranking!" (message 0x50006) in the message window. */
void OpenSalesRanking(void *self, s32 list, s32 period, s32 rank)
{
  ShopScene *scene = self;
  u8 *motion;
  SetCaseKind(&scene->itemPanel, 0);
  LoadMenuBackgroundResources(&scene->itemPanel);
  gShopShelfPage = list;
  gShopEntryTab = period;
  gShopSlot = rank;
  SetMenuPanelControlsVisibility(scene);
  SetControlVisibility(&scene->list6954, 1);
  SetControlVisibility(&scene->tabList, 1);
  SetControlVisibility(&scene->entryList, 1);
  SetControlVisibility(&scene->panelList, 1);
  SetControlVisibility(&scene->panelSprites[0], 0);
  SetAnimationActive(&scene->panelSprites[1], 0);
  SeekControlAnimationToEnd(&scene->panelSprites[1]);
  /* These sprites are addressed as byte offsets from the scene taken as a
   * void pointer (`self`): tabSprites[6] and [7] (0x7514, 0x7684), the tabs
   * from 0x6C74, entrySprites[20] (0xADFC), the entries from 0x913C and
   * entryList's motion (0x9088). With the members (&scene->tabSprites[i]) or
   * a ShopScene pointer the compiler keeps 0x6C74 in a register and the
   * code differs. */
  MoveControlToControl(self + 0x7514, (void *) ((gShopShelfPage * 0x170) + (self + 0x6C74)));
  SetEntryAnimation(&scene->tabSprites[SHOP_RANKING_LIST_MARKER], 0, gShopShelfPage);
  MoveControlToControl(self + 0x7684, (void *) (((gShopEntryTab + SHOP_RANKING_PERIOD_TABS) * 0x170) + ((s32) (self + 0x6C74))));
  MoveControlToControl(self + 0xADFC, (void *) ((gShopSlot * 0x170) + ((s32) (self + 0x913C))));
  motion = self + 0x9088;
  *(short *)(motion + 0x14) = 0; /* the motion's x and y */
  *(short *)(motion + 0x16) = 0;
  UpdateAnimationTimer(motion);
  SortMenuEntriesByScore(scene, 0, 0);
loop:
  if (LoadRankingNames(scene) != 0)
  {
    SortMenuEntriesByScore(scene, 0, 0);
    goto loop;
  }
  RefreshRankingTabs(scene, 1);
  FinishListAnimations(scene, &scene->actionList);
  DrawSalesRanking(scene);
  if (IsTutorialScriptDone(gTutorialScript) == 0)
  {
    return;
  }
  SetMessageWindowText(scene->base.messageWindow, (s32) GetMessageString(gMessageBank, SHOP_MSG_TOP_TEN));
}
