#include "wwdiy/center_exchange.h"
extern SceneCallback gCenterSteps[];
extern int StopStepAndLock(void);
extern void *GetTransferHolder(void);
extern void Transfer_AnswerEvent(void *worker, int answer);

/* Yes in a window of the Wi-Fi dialogue: answers the worker and goes on. */
void AnswerWifiYes(CenterScene *scene)
{
  extern void SetCenterStep(CenterScene *, int, SceneCallback);
  SceneCallback step;
  if (StopStepAndLock() == 0)
  {
    Transfer_AnswerEvent(GetTransferHolder(), TRANSFER_ANSWER_YES);
    step.function = gCenterSteps[117] /* RunWifiDialogue */.function;
    step.adjust = gCenterSteps[117].adjust - SCENE_CALLBACK_ADJUST;
    SetCenterStep(scene, 1, step);
  }
}
