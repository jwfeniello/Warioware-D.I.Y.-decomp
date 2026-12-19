/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetOkFollowsKeyboard ov005_021f8598_usa_SetTransferMenuAction
#define gNoCallback target_020bfc00
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern "C" {
extern SceneCallback gCenterSteps[], gNoCallback;
}

/* Makes the footer's OK button follow the keyboard's while `follow` is set. */
extern "C" void SetOkFollowsKeyboard(CenterScene *scene, int follow) {
  SceneCallback step, result;
  if (follow) {
    step = gCenterSteps[143] /* UpdateOkFromKeyboard */;
    step.adjust -= SCENE_CALLBACK_ADJUST;
    result = step;
  } else
    result = gNoCallback;
  scene->footerButtons[CENTER_BUTTON_OK].step = result;
}
