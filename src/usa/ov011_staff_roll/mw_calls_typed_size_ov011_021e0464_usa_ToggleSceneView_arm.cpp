/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ToggleStaffRollPause ov011_021e0464_usa_ToggleSceneView
#define ShowButtonStateAndPlaySound target_02037bd4
#define SetStaffRollPaused target_021e3190
/* NAMES END */
#include "wwdiy/staff_roll.h"
extern "C" {
void ShowButtonStateAndPlaySound(StaffRoll *, MenuSprite *, int, int, int);
void SetStaffRollPaused(StaffRoll *, int);
}

/* STAFF_STEP_PAUSE, the pause button's press handler: unless a pause menu
 * item was pressed, plays the button's press animation and sound and
 * pauses or resumes the staff roll. */
extern "C" void ToggleStaffRollPause(StaffRoll *scene, MenuSprite *button) {
  if (scene->inputLocked)
    return;
  ShowButtonStateAndPlaySound(scene, button, 0, 1, 0);
  if (scene->paused) {
    scene->paused = 0;
  } else {
    scene->paused = 1;
  }
  SetStaffRollPaused(scene, scene->paused);
}
