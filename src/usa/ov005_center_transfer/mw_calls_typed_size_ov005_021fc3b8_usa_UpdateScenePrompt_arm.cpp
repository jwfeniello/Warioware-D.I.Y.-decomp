/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RunWifiStep ov005_021fc3b8_usa_UpdateScenePrompt
#define gNoCallback target_020bfc00
#define CanRunStep target_021fc1d8
#define IsPackStepBlocked target_02203548
#define Transfer_IsLevelBusy target_0202644c
#define IsWifiStepBlocked target_02201358
#define IsWindowOpen target_02202b54
#define GetTransferHolder target_020263b8
#define RunStepAction target_021fc198
#define CancelPromptWindow target_020387d4
#define SetCenterStep target_021fc004
#define StopSoundEffect target_02005bb0
/* NAMES END */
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
