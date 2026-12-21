#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern "C" SceneCallback gCenterStepWatchPartnerAtShelf;
#define kStopExchange gCenterSteps2[13]  /* 021e61b4 */
#define kWatchPartnerAtShelf gCenterStepWatchPartnerAtShelf  /* 021e606c */

/* The exchange shelf is free again: guards the link, watches for the
 * partner's commands and unlocks the touch screen. */
extern "C" void ResumeExchangeShelf(CenterScene *scene) {
  WatchLink(scene, 1, 1, kStopExchange);
  StartLinkStep(scene, kWatchPartnerAtShelf);
  scene->root.flags = (scene->root.flags & ~SCENE_CONTROL_LOCKED);
  SetFooterButton(scene, CENTER_BUTTON_OK, 0, 0);
}
