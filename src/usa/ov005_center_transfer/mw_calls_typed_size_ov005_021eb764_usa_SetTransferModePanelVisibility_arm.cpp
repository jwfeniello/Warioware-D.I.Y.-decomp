/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowCrateOwnerPage ov005_021eb764_usa_SetTransferModePanelVisibility
#define QueueCanvasToVram target_01ff87cc
#define ResetCrateOwnerCards target_021ebcf4
#define HighlightCrateOwnerCard target_021ebd38
#define SetFooterButton target_0220185c
#define SetSelectionMarkShape target_022025a8
#define SetControlVisibility target_0200ea20
#define DrawBoardHeading target_021fb9c4
#define SetSignalShown target_02201bec
#define SetCenterStep target_021fc004
#define SetBoardScreen target_021fa784
#define SetTopScreen target_021fa5b0
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kStartCrateOwnerPageStep gCenterSteps[355]  /* 021eb990 */
#define kPressCrateOwnerBack gCenterSteps[354]  /* 021eba48 */
#define kOpenChosenCrates gCenterSteps[353]  /* 021ebba0 */
extern "C" {
extern int gCenterCrateOwner;
extern CenterWork *gCenterWork;
void QueueCanvasToVram(void *canvas, int target, int vram), ResetCrateOwnerCards(CenterScene *),
    HighlightCrateOwnerCard(CenterScene *, unsigned char *card);
}
typedef void (*ClearMethod)(void *canvas, int color);

/* Page: the Warehouse's menu, "Storage Crates", with the cards "Your Crates"
 * and "Friend Crates". Entering it forgets what was known of the crates, so
 * that they are asked for again. */
extern "C" void ShowCrateOwnerPage(CenterScene *scene, int show, int enter, int moving) {
  if (moving)
    return;
  int entering = 0;
  if (show && enter)
    entering = 1;
  int leaving = 0;
  if (!show && !enter)
    leaving = 1;
  if (show) {
    scene->heading = CENTER_HEADING_CRATES;
    DrawBoardHeading(scene);
    SetSignalShown(scene, 1, 1);
    SceneCallback step = kStartCrateOwnerPageStep;
    step.adjust -= SCENE_CALLBACK_ADJUST;
    SetCenterStep(scene, 1, step);
    scene->footerCallbacks[CENTER_BUTTON_BACK] = kPressCrateOwnerBack;
    SetFooterButton(scene, CENTER_BUTTON_BACK, 1, 0);
    scene->footerCallbacks[CENTER_BUTTON_OK] = kOpenChosenCrates;
    SetFooterButton(scene, CENTER_BUTTON_OK, 1, 0);
    SetSelectionMarkShape(scene, 3);
    if (enter)
      gCenterCrateOwner = CENTER_CRATE_OWN;
    SetBoardScreen(scene, 5);
    ((ClearMethod *)scene->text28BD8.charCanvas.methods)[1](&scene->text28BD8.charCanvas, 0);
    QueueCanvasToVram(&scene->text28BD8, 22, 32);
    if (entering) {
      gCenterWork->ownCrateChecked = 0;
      gCenterWork->friendCratesChecked = 0;
    }
  } else if (!enter)
    SetSelectionMarkShape(scene, 0);
  if (entering || leaving)
    SetTopScreen(scene, 1);
  scene->inWarehouse = !leaving;
  SetControlVisibility(CENTER_CARD_SPRITE(scene, 0) + CENTER_CARD_YOUR_CRATES, show);
  SetControlVisibility(CENTER_CARD_SPRITE(scene, 0) + CENTER_CARD_FRIEND_CRATES, show);
  ResetCrateOwnerCards(scene);
  if (show) {
    int card = CENTER_CARD_WAREHOUSE;
    switch (gCenterCrateOwner) {
    case CENTER_CRATE_OWN:
      card = CENTER_CARD_YOUR_CRATES;
      break;
    case CENTER_CRATE_FRIEND:
      card = CENTER_CARD_FRIEND_CRATES;
      break;
    }
    HighlightCrateOwnerCard(scene, (unsigned char *)scene->cards + card * 0x170);
  }
}
