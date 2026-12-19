/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResumeWifiDialogue ov005_022010cc_usa_related_routine
#define StopStepAndLock target_021fc6c4
#define GetTransferContext_020263b8 target_020263b8_a0
#define ClearWifiErrors target_022003f0_a1
#define SetCenterStep target_021fc004_a2268080218
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern SceneCallback gCenterSteps[];
extern int StopStepAndLock(void);
extern void *GetTransferContext_020263b8(void);
extern void ClearWifiErrors(CenterScene *);

/* OK after an error in the Wi-Fi dialogue: clears the error and goes on. */
void ResumeWifiDialogue(CenterScene *scene)
{
  extern void SetCenterStep(CenterScene *, int, SceneCallback);
  SceneCallback step;
  if (StopStepAndLock() == 0)
  {
    GetTransferContext_020263b8(); ClearWifiErrors(scene);
    step.function = gCenterSteps[106] /* RunWifiDialogue */.function;
    step.adjust = gCenterSteps[106].adjust - SCENE_CALLBACK_ADJUST;
    SetCenterStep(scene, 1, step);
  }
}
