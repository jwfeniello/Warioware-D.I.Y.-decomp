/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RunPlainStep ov005_021fc144_usa_ghidra_stack
#define CanRunStep target_021fc1d8
#define IsPackStepBlocked target_02203548
#define FinishStepWindow target_021fc050
#define RunStepAction target_021fc198
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern int CanRunStep();
extern int IsPackStepBlocked();
extern void FinishStepWindow();
extern void RunStepAction();

/* The step of StartPlainStep. */
void RunPlainStep(CenterScene *scene)
{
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
    RunStepAction(scene);
  }
  FinishStepWindow(scene);
  return;
}
