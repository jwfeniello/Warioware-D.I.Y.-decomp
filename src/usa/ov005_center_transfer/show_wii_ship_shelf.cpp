#include "wwdiy/center_calls.h"
#include "wwdiy/decls/main_data.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kLeaveWiiShipShelf gCenterSteps[419]  /* 021e9730 */
#define kAskShipToWii gCenterSteps[418]  /* 021e9930 */
#define kStopWiiShipping gCenterSteps[417]  /* 021e966c */

/* Page: the own shelf for shipping to the Wii. "Select the product you'd
 * like to ship.", buttons "Back" and "Send". */
extern "C" void ShowWiiShipShelf(CenterScene *scene, int show, int enter, int moving) {
  int leaving = 0;
  if (!show && !enter)
    leaving = 1;
  if (moving)
    return;
  if (show) {
    SetSignalShown(scene, 1, 0);
    ShowHint(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x38)), 0);
    SetFooterButton(scene, CENTER_BUTTON_OK, 0, enter);
    if (enter) {
      SetFooterButton(scene, CENTER_BUTTON_BACK, 1, enter);
      SetFooterButton(scene, CENTER_BUTTON_SEND, 1, enter);
    }
    scene->footerCallbacks[CENTER_BUTTON_BACK] = kLeaveWiiShipShelf;
    scene->footerCallbacks[CENTER_BUTTON_SEND] = kAskShipToWii;
    scene->kindTab = SAVE_KIND_GAME;
    SelectKindTab(scene, scene->kindTab, 0, 0);
    gCenterCrateKind = SAVE_KIND_GAME;
    scene->sending = 1;
    OpenShelf(scene, 0, scene->sending, scene->kindTab, -1);
    scene->root.flags &= ~SCENE_CONTROL_LOCKED;
    if (enter)
      SetControlVisibility(&scene->kindTabList, 1);
    WatchLink(scene, 1, 1, kStopWiiShipping);
  } else if (!enter) {
    SetControlVisibility(&scene->shelf, 0);
    ShowCase(scene, 0, 1, 0);
    SetControlVisibility(&scene->titleSprites[0], 0);
    SetControlVisibility(&scene->kindTabList, 0);
    ShowCaseTurnButton(scene, 0, 1);
    HideFooterButtons(scene);
  }
  SetControlVisibility(&scene->boardList, leaving);
  SetControlVisibility(&scene->paperList, leaving);
  SetControlVisibility(&scene->crateList, leaving);
}
