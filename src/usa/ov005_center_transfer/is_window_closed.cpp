#include "wwdiy/center_exchange.h"

/* No window is shown, opening or closing. */
extern "C" int IsWindowClosed(CenterScene *scene) {
  SceneCallback step = scene->base.promptList.step;
  if (step.function)
    return 0;
  return MENU_CONTROL_BITS(&scene->base.promptList)->visible ? 0 : 1;
}
