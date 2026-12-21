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
