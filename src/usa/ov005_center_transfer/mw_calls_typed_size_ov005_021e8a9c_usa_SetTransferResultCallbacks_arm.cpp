/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadWiiAnswer ov005_021e8a9c_usa_SetTransferResultCallbacks
#define ReadPartnerCommand target_021e5a34
#define gNoCallback target_020bfc00
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kReceiveWiiKind gCenterSteps2[80]  /* 021e8b48 */
#define kStopWaitingForWii gCenterSteps2[84]  /* 021e8d34 */

/* Step: the Wii's player has decided. A product: its kind comes next. None:
 * the window closes and the Wii menu stays. */
extern "C" void ReadWiiAnswer(CenterScene *scene) {
  int command = ReadPartnerCommand(scene->link, 1);
  switch (command) {
  case CENTER_LINK_SEND: {
    scene->requestStep = kReceiveWiiKind;
    break;
  }
  case CENTER_LINK_NO: {
    SceneCallback onClose = kStopWaitingForWii;
    onClose.adjust -= SCENE_CALLBACK_ADJUST;
    scene->base.onClose = onClose;
    scene->requestStep = gNoCallback;
    break;
  }
  case CENTER_LINK_NONE:
    break;
  default:
    scene->linkFailed = 1;
    break;
  }
}
