/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartLinkStep ov005_021fc26c_usa_StartTransferPromptAction
#define SetCenterStep target_021fc004
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern "C" {
extern SceneCallback gCenterSteps[];
void SetCenterStep(CenterScene *, int, SceneCallback);
}

/* Starts a step of the wireless exchange: `action` becomes requestStep and
 * runs every frame, except while a product is being loaded or packed or the
 * link has failed (WatchLinkErrors then shows the error), until it clears
 * itself; then the window closes. */
extern "C" void StartLinkStep(CenterScene *scene, SceneCallback action) {
  SceneCallback step = gCenterSteps[89] /* RunLinkStep */;
  step.adjust -= SCENE_CALLBACK_ADJUST;
  SetCenterStep(scene, 1, step);
  scene->requestStep = action;
  scene->timer = 0;
}
