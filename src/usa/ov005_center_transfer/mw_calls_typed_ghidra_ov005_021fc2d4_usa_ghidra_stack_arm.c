/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RunLinkStep ov005_021fc2d4_usa_ghidra_stack
#define CanRunStep target_021fc1d8
#define HasLinkError target_021fff88
#define IsPackStepBlocked target_02203548
#define GetTransferStateByte target_0201dc54
#define gMpMgr target_021a2b34
#define FinishStepWindow target_021fc050
#define RunStepAction target_021fc198
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern int CanRunStep();
extern int HasLinkError();      /* the link has an error */
extern int IsPackStepBlocked();
extern unsigned char GetTransferStateByte(); /* the wireless session is resetting or failing */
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
    sessionState = GetTransferStateByte((*(unsigned int * *)gMpMgr));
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
