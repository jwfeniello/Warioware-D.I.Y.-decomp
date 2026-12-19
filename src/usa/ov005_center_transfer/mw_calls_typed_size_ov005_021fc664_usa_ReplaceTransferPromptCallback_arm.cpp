/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReplaceStep ov005_021fc664_usa_ReplaceTransferPromptCallback
#define SetCenterStep target_021fc004
#define CanRunStep target_021fc1d8
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern "C" {
void SetCenterStep(CenterScene *, int, SceneCallback);
int CanRunStep(CenterScene *);
}

/* Makes the calling function the scene's step, so that it runs again next
 * frame. Returns whether it may go on now: yes when no step was set. */
extern "C" int ReplaceStep(CenterScene *scene, SceneCallback self) {
  int hadStep = scene->stepSet;
  SceneCallback step = self;
  step.adjust -= SCENE_CALLBACK_ADJUST;
  SetCenterStep(scene, 1, step);
  if (!hadStep)
    return 1;
  return CanRunStep(scene);
}
