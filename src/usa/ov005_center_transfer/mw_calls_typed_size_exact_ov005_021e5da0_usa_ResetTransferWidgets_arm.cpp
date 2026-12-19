/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetBoxChoice ov005_021e5da0_usa_ResetTransferWidgets
#define HighlightControl target_02201a5c
/* NAMES END */
#include "wwdiy/center_calls.h"

/* Shows the box "Send" and the catalog "View" unpressed. */
extern "C" void ResetBoxChoice(CenterScene *scene) {
  HighlightControl(scene, &scene->choiceSprites[0], 0, 1);
  CenterSpriteBytes *boxes = (CenterSpriteBytes *)scene->choiceSprites;
  HighlightControl(scene, &boxes[1], 0, 1);
}
