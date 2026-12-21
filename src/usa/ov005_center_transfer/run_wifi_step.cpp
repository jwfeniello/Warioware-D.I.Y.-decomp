#include "wwdiy/center_exchange.h"
extern "C" {
extern SceneCallback gNoCallback;
int CanRunStep(CenterScene *), IsPackStepBlocked(CenterScene *),
    Transfer_IsLevelBusy(unsigned char *worker),      /* statusLevelBusy */
    IsWifiStepBlocked(CenterScene *), IsWindowOpen(CenterScene *);
unsigned char *GetTransferHolder();
void RunStepAction(CenterScene *), CancelPromptWindow(CenterScene *),
    SetCenterStep(CenterScene *, int, SceneCallback),
    StopSoundEffect(unsigned char *, int);
}

/* The step of StartWifiStep. Unlike the others it ends only while the window
 * is open, after its second. */
extern "C" void RunWifiStep(CenterScene *scene) {
  if (!CanRunStep(scene))
    return;
  if (scene->requestStep.function) {
    if (!scene->saveIdle)
      return;
    if (IsPackStepBlocked(scene))
      return;
    if (Transfer_IsLevelBusy(GetTransferHolder()))
      return;
    if (IsWifiStepBlocked(scene))
      return;
    RunStepAction(scene);
  }
  if (scene->requestStep.function)
    return;
  if (scene->timer < CENTER_WINDOW_FRAMES)
    return;
  if (!IsWindowOpen(scene))
    return;
  CancelPromptWindow(scene);
  SetCenterStep(scene, 0, gNoCallback);
  StopSoundEffect(scene->soundA, 15);
}
