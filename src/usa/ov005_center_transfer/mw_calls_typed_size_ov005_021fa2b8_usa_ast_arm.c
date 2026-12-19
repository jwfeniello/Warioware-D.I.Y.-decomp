/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartStockProduct ov005_021fa2b8_usa_ast
#define SetCenterStep target_021fc004_a2268080218
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern SceneCallback gCenterSteps[];

/* Starts the step that saves the shelf with the received product on it, with
 * the controls locked. */
void StartStockProduct(CenterScene *scene)
{
  extern void SetCenterStep(CenterScene *, int, SceneCallback);
  SceneCallback step;
  scene->root.flags = (unsigned char) (scene->root.flags | SCENE_CONTROL_LOCKED);
  step.function = gCenterSteps[288] /* StockProduct */.function;
  step.adjust = gCenterSteps[288].adjust - SCENE_CALLBACK_ADJUST;
  SetCenterStep(scene, 1, step);
}
