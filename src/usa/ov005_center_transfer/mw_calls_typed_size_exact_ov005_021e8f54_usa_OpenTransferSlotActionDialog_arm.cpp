/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowWiiStockingShelf ov005_021e8f54_usa_OpenTransferSlotActionDialog
#define RunShelfPage target_021f9d50
#define gNoCallback target_020bfc00
#define StopWatchingLink target_021fff00
#define ShowHint target_021fc71c
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define SetControlVisibility target_0200ea20
#define ShowCaseTurnButton target_02201cac
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kReturnToWiiMenu gCenterSteps2[139]  /* 021e9364 */
#define kReportWiiStockingStep gCenterSteps2[140]  /* 021e9054 */
extern "C" {
extern int gCenterCrateKind;
/* OpenShelfPage (0x021f9d50), probably: a shelf page for choosing (0: for
 * stocking) a product, with the page's show, enter and moving and the
 * callbacks onShelfBack-4: 0 when it has closed, 1 after the product is
 * stocked. */
void RunShelfPage(CenterScene *, int choosing, int show, int enter, int moving, SceneCallback,
                                        SceneCallback, SceneCallback, SceneCallback, SceneCallback);
}

/* Page: the shelf for a product from the Wii. "Decide where to stock this
 * item. Drag it from the hand to the shelf." */
extern "C" void ShowWiiStockingShelf(CenterScene *scene, int show, int enter, int moving) {
  StopWatchingLink(scene);
  gCenterCrateKind = scene->productKind;
  SceneCallback none = gNoCallback;
  /* volatile: the last one is loaded again */
  RunShelfPage(scene, 0, show, enter, moving, kReturnToWiiMenu, kReportWiiStockingStep, none, none,
                                     *(volatile SceneCallback *)&gNoCallback);
  if (show)
    ShowHint(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x34)), 0);
  else {
    SetControlVisibility(&scene->titleSprites[0], 0);
    ShowCaseTurnButton(scene, 0, 1);
  }
}
