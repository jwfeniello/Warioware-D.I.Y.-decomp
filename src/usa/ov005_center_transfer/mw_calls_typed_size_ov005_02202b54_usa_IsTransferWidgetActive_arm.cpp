/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsWindowOpen ov005_02202b54_usa_IsTransferWidgetActive
/* NAMES END */
#include "wwdiy/center_exchange.h"

/* A window is open: shown, and not opening or closing. */
extern "C" int IsWindowOpen(CenterScene *scene) {
  SceneCallback step = scene->base.promptList.step;
  if (step.function)
    return 0;
  return MENU_CONTROL_BITS(&scene->base.promptList)->visible ? 1 : 0;
}
