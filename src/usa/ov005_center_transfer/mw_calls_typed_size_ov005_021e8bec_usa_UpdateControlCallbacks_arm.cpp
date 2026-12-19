/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WaitForWiiHeader ov005_021e8bec_usa_UpdateControlCallbacks
#define AreHandlesDoneB target_021ffa80
#define gNoCallback target_020bfc00
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kBeginWiiDelivery gCenterSteps2[104]  /* 021e8c58 */

/* Step: kind and size of the Wii's product are known; the window closes and
 * BeginWiiDelivery opens the next one. */
extern "C" void WaitForWiiHeader(CenterScene *scene) {
  int done = AreHandlesDoneB(scene, 0, 1, 0);
  if (done == 0)
    return;
  {
    SceneCallback onClose = kBeginWiiDelivery;
    onClose.adjust -= SCENE_CALLBACK_ADJUST;
    scene->base.onClose = onClose;
  }
  scene->requestStep = gNoCallback;
}
