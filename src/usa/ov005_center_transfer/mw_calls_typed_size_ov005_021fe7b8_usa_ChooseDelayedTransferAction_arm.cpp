/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CloseRefusalWindow ov005_021fe7b8_usa_ChooseDelayedTransferAction
#define gNoCallback target_020bfc00
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern "C" {
extern SceneCallback gCenterSteps[], gNoCallback;
}

/* The "no" has been sent and the window has had its second: says that this
 * player refused (refusingText), or returns to the search at once when the
 * search has no such text. */
extern "C" void CloseRefusalWindow(CenterScene *scene) {
  if (scene->timer >= CENTER_WINDOW_FRAMES) {
    SceneCallback next;
    if (scene->refusingText >= 0)
      next = gCenterSteps[44] /* ShowRefusedByPlayer */;
    else
      next = gCenterSteps[6] /* RestartPartnerSearch */;
    SceneCallback onClose = next;
    onClose.adjust -= SCENE_CALLBACK_ADJUST;
    scene->base.onClose = onClose;
    scene->requestStep = gNoCallback;
  }
}
