/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressFooterButton ov005_02201898_usa_callback_state
#define HighlightControl target_02201a5c
/* NAMES END */
#include "wwdiy/center_exchange.h"
typedef void (CenterScene::*Callback)(MenuSprite *);
extern "C" void HighlightControl(CenterScene *, MenuSprite *, int, int);

/* Press handler of all the footer's buttons (__sinit puts it in their layout
 * records): animates the button and runs its entry of footerCallbacks, if the
 * button has slid in. */
extern "C" void PressFooterButton(CenterScene *scene, MenuSprite *button) {
  for (int i = 0; i < CENTER_BUTTONS; i++) {
    if (scene->footerButtons + i == button) {
      if (*(int *)button->motion <= 0) {
        HighlightControl(scene, button, 1, 1);
        if (((Callback *)scene->footerCallbacks)[i])
          (scene->*(((Callback *)scene->footerCallbacks)[i]))(button);
      }
      return;
    }
  }
}
