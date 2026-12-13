/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressStaffContinue ov011_021e04c0_usa_point_update
#define RestartControlAnimation target_0200f274
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "wwdiy/staff_roll.h"

void RestartControlAnimation(void *, unsigned short);
void ActivateButtonAndPlaySound(StaffRoll *, MenuSprite *, unsigned char, int, int);

/* STAFF_STEP_PRESS_CONTINUE, the pause menu's continue button: once,
 * locks input, plays the press animation and sound, locks the scene's
 * control and restarts the button's animation; when it ends
 * STAFF_STEP_RESUME closes the menu. */
void PressStaffContinue(StaffRoll *scene, MenuSprite *button) {
    if (scene->inputLocked == 0) {
        scene->inputLocked = 1;
        ActivateButtonAndPlaySound(scene, button, 0U, 1, 0);
        scene->base.control.flags |= SCENE_CONTROL_LOCKED;
        RestartControlAnimation(button, 8U);
        {
            SceneCallback step;
            step.function = gStaffSteps[STAFF_STEP_RESUME].function;
            step.adjust = gStaffSteps[STAFF_STEP_RESUME].adjust - SCENE_CALLBACK_ADJUST;
            button->done = step;
        }
    }
}
