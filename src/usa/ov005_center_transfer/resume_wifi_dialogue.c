#include "wwdiy/center_exchange.h"
extern SceneCallback gCenterSteps[];
extern int StopStepAndLock(void);
extern void *GetTransferHolder(void);
extern void ClearWifiErrors(CenterScene *);

/* OK after an error in the Wi-Fi dialogue: clears the error and goes on. */
void ResumeWifiDialogue(CenterScene *scene)
{
  extern void SetCenterStep(CenterScene *, int, SceneCallback);
  SceneCallback step;
  if (StopStepAndLock() == 0)
  {
    GetTransferHolder(); ClearWifiErrors(scene);
    step.function = gCenterSteps[106] /* RunWifiDialogue */.function;
    step.adjust = gCenterSteps[106].adjust - SCENE_CALLBACK_ADJUST;
    SetCenterStep(scene, 1, step);
  }
}
