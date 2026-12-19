/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StepWifiProgress ov005_02200e60_usa_AdvanceTimedTransferPrompt
#define gNoCallback target_020bfc00
#define CanRunStep target_021fc1d8
#define GetTransferContext_020263b8 target_020263b8
#define CloseWindowOnWifiError target_022004ac
#define Transfer_AnswerEvent target_02026584
#define IsWindowOpen target_02202b54
#define CancelPromptWindow target_020387d4
#define StopSoundEffect target_02005bb0
#define SetCenterStep target_021fc004
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern "C" {
extern SceneCallback gCenterSteps[], gNoCallback;
extern CenterWork *gCenterWork;
int CanRunStep(CenterScene *), GetTransferContext_020263b8(),
    CloseWindowOnWifiError(CenterScene *, int, int),
    Transfer_AnswerEvent(int worker, int answer), IsWindowOpen(CenterScene *);
void CancelPromptWindow(CenterScene *), StopSoundEffect(unsigned char *, int),
    SetCenterStep(CenterScene *, int, SceneCallback);
}

/* Step behind a progress window of the Wi-Fi dialogue: after a second it
 * answers the worker "done", which the worker takes only once it is connected
 * (or disconnected); then the window closes and the dialogue goes on. An error
 * while connecting is shown after the window has closed. */
extern "C" void StepWifiProgress(CenterScene *scene) {
  if (!CanRunStep(scene))
    return;
  int worker = GetTransferContext_020263b8();
  if (!CENTER_WIFI->connectGoal && CloseWindowOnWifiError(scene, 0, 0)) {
    SceneCallback onClose = gCenterSteps[121] /* ShowWifiDialogueError */;
    onClose.adjust -= SCENE_CALLBACK_ADJUST;
    scene->base.onClose = onClose;
    return;
  }
  if (scene->timer < CENTER_WINDOW_FRAMES || !Transfer_AnswerEvent(worker, TRANSFER_ANSWER_DONE))
    return;
  if (IsWindowOpen(scene)) {
    scene->base.onClose = gNoCallback;
    CancelPromptWindow(scene);
    StopSoundEffect(scene->soundA, 15);
  }
  SceneCallback step = gCenterSteps[118] /* RunWifiDialogue */;
  step.adjust -= SCENE_CALLBACK_ADJUST;
  SetCenterStep(scene, 1, step);
}
