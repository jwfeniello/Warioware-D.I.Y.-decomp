/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResumeStaffRoll ov011_021e0538_usa_field_argument
#define UpdateAnimationTimer target_0200d814
#define SetStaffRollPaused target_021e3190
/* NAMES END */
#include "wwdiy/staff_roll.h"

void UpdateAnimationTimer(void *);
void SetStaffRollPaused(StaffRoll *, unsigned char);

/* STAFF_STEP_RESUME, when the continue button's animation ends: unlocks
 * input and the scene's control, resets the button's animation and
 * resumes the staff roll. */
void ResumeStaffRoll(StaffRoll *scene, MenuSprite *button) {
    scene->inputLocked = 0;
    scene->base.control.flags = (unsigned char)(scene->base.control.flags & ~SCENE_CONTROL_LOCKED);
    UpdateAnimationTimer(button->motion);
    scene->paused = 0;
    SetStaffRollPaused(scene, scene->paused);
}
