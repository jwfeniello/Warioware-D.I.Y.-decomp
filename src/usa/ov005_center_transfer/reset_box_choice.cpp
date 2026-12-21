#include "wwdiy/center_calls.h"

/* Shows the box "Send" and the catalog "View" unpressed. */
extern "C" void ResetBoxChoice(CenterScene *scene) {
  HighlightControl(scene, &scene->choiceSprites[0], 0, 1);
  CenterSpriteBytes *boxes = (CenterSpriteBytes *)scene->choiceSprites;
  HighlightControl(scene, &boxes[1], 0, 1);
}
