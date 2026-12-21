#include "wwdiy/center_exchange.h"
extern int CanRunStep();
extern int HasLinkError();      /* the link has an error */
extern int IsPackStepBlocked();
extern unsigned char IsMpSessionBusy(); /* the wireless session is resetting or failing */
extern unsigned char gMpMgr[];
extern void FinishStepWindow();
extern void RunStepAction();

/* The step of StartLinkStep. */
void RunLinkStep(CenterScene *scene)
{
  unsigned char sessionState;
  int answer;

  answer = CanRunStep();
  if (answer == 0) {
    return;
  }
  if (scene->requestStep.function != 0) {
    if (scene->saveIdle == '\0') {
      return;
    }
    answer = IsPackStepBlocked(scene);
    if (answer != 0) {
      return;
    }
    sessionState = IsMpSessionBusy((*(unsigned int * *)gMpMgr));
    if (sessionState != '\0') {
      return;
    }
    answer = HasLinkError(scene);
    if (answer != 0) {
      return;
    }
    RunStepAction(scene);
  }
  FinishStepWindow(scene);
  return;
}
