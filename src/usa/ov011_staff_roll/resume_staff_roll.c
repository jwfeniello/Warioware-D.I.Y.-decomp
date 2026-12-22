#include "wwdiy/staff_roll.h"
#include "wwdiy/decls/main_graphics.h"

void SetStaffRollPaused(StaffRoll *, unsigned char);

/* STAFF_STEP_RESUME, when the continue button's animation ends: unlocks
 * input and the scene's control, resets the button's animation and
 * resumes the staff roll. */
void ResumeStaffRoll(StaffRoll *scene, MenuSprite *button) {
    scene->inputLocked = 0;
    scene->base.control.flags = (unsigned char)(scene->base.control.flags & ~SCENE_CONTROL_LOCKED);
    ClearMotion(button->motion);
    scene->paused = 0;
    SetStaffRollPaused(scene, scene->paused);
}
