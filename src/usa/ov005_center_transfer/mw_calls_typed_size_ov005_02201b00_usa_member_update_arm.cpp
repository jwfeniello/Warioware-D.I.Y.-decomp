/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectControl ov005_02201b00_usa_member_update
#define HighlightControl target_02201a5c
#define MarkControl target_022026c4
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern "C" void HighlightControl(CenterScene *, int, int, int),
    MarkControl(CenterScene *, int);
typedef void (CenterScene::*Callback)();

/* Selects one of a group of controls: runs `unselect`, which puts the group
 * back to its plain look, highlights the control and moves the red frame to
 * it. Nothing happens if it is selected already. */
extern "C" void SelectControl(CenterScene *scene, int control,
                                                 Callback unselect) {
  if (scene->focused == control)
    return;
  CenterScene *receiver = scene;
  if (unselect)
    (receiver->*unselect)();
  HighlightControl(scene, control, 1, 1);
  MarkControl(scene, control);
  scene->focused = control;
}
