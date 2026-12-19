/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenStoreAfterDownload ov005_021eb4f4_usa_CheckTransferMenuReadiness
#define gNoCallback target_020bfc00
#define gCenterStepUnlockWfcMenu target_02205af0
#define gCenterStepOpenStorePage target_02205ad8
#define StopStepAndLock target_021fc6c4
#define ShowPendingWifiError target_02200620
#define SetCenterStep target_021fc004
#define ShowWindowText target_021fcb2c
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ShowPromptSingleA target_02038514
#define StartCenterFadeOut target_0220276c
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern "C" SceneCallback gCenterStepUnlockWfcMenu;
extern "C" SceneCallback gCenterStepOpenStorePage;
#define kUnlockWfcMenu gCenterStepUnlockWfcMenu  /* 021ea7c8 */
#define kLeaveStoreAfterError gCenterSteps[142]  /* 021eb6f4 */
#define kLeaveClosedStore gCenterSteps[360]  /* 021eb6ac */
#define kOpenStorePage gCenterStepOpenStorePage  /* 021eb640 */
extern "C" {
extern CenterWork *gCenterWork;
int StopStepAndLock(CenterScene *),
    ShowPendingWifiError(CenterScene *, SceneCallback onDisconnected, SceneCallback onFailed);
}

/* The window "Downloading information..." has closed. After an error its
 * message is shown instead; "The NinSoft Store is closed." or the store. */
extern "C" void OpenStoreAfterDownload(CenterScene *scene) {
  if (StopStepAndLock(scene) || ShowPendingWifiError(scene, kUnlockWfcMenu, kLeaveStoreAfterError))
    return;
  SetCenterStep(scene, 0, gNoCallback);
  scene->root.flags &= ~SCENE_CONTROL_LOCKED;
  if (gCenterWork->store.closed) {
    ShowWindowText(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x7d)), &scene->control28610,
                           &scene->baseWindow1);
    SceneCallback onOk = kLeaveClosedStore;
    onOk.adjust -= SCENE_CALLBACK_ADJUST;
    ShowPromptSingleA(scene, onOk, gNoCallback);
  } else {
    StartCenterFadeOut(scene, kOpenStorePage, 1, 1, 1);
    SetCenterStep(scene, 0, gNoCallback);
  }
}
