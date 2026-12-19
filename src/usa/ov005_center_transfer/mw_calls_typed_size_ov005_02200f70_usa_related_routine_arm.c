/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnswerWifiYes ov005_02200f70_usa_related_routine
#define StopStepAndLock target_021fc6c4
#define GetTransferContext_020263b8 target_020263b8_a0
#define Transfer_AnswerEvent target_02026584_a2
#define SetCenterStep target_021fc004_a2268080218
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern SceneCallback gCenterSteps[];
extern int StopStepAndLock(void);
extern void *GetTransferContext_020263b8(void);
extern void Transfer_AnswerEvent(void *worker, int answer);

/* Yes in a window of the Wi-Fi dialogue: answers the worker and goes on. */
void AnswerWifiYes(CenterScene *scene)
{
  extern void SetCenterStep(CenterScene *, int, SceneCallback);
  SceneCallback step;
  if (StopStepAndLock() == 0)
  {
    Transfer_AnswerEvent(GetTransferContext_020263b8(), TRANSFER_ANSWER_YES);
    step.function = gCenterSteps[117] /* RunWifiDialogue */.function;
    step.adjust = gCenterSteps[117].adjust - SCENE_CALLBACK_ADJUST;
    SetCenterStep(scene, 1, step);
  }
}
