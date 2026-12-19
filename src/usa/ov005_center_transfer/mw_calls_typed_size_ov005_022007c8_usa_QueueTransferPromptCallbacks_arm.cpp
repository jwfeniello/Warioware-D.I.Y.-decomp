/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartWifiDialogue ov005_022007c8_usa_QueueTransferPromptCallbacks
#define SetCenterStep target_021fc004
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern "C" {
extern CenterWork *gCenterWork;
extern SceneCallback gCenterSteps[];
void SetCenterStep(CenterScene *, int, SceneCallback);
}

/* Starts the dialogue that connects to Nintendo WFC or disconnects from it
 * (`goal`, enum CenterConnectState) and then runs `onOnline`, or `onOffline`
 * if the player ends up offline. */
extern "C" void StartWifiDialogue(CenterScene *scene, SceneCallback onOnline, SceneCallback onOffline,
                                             int goal) {
  CENTER_WIFI->connectGoal = goal;
  CENTER_WIFI->connectState = CENTER_WIFI->connectGoal;
  CENTER_WIFI->onOnline = onOnline;
  CENTER_WIFI->onOffline = onOffline;
  SceneCallback step = gCenterSteps[32] /* RunWifiDialogue */;
  step.adjust -= SCENE_CALLBACK_ADJUST;
  SetCenterStep(scene, 1, step);
  scene->timer = 0;
  scene->root.flags |= SCENE_CONTROL_LOCKED;
}
