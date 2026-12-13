/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressStaffQuit ov011_021e0578_usa_point_update
#define RestartControlAnimation target_0200f274
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "wwdiy/staff_roll.h"

void RestartControlAnimation(void *, unsigned short);
void ActivateButtonAndPlaySound(StaffRoll *, MenuSprite *, unsigned char, int, int);

/* STAFF_STEP_PRESS_QUIT, the pause menu's quit button: once, locks input,
 * plays the press animation and sound, locks the scene's control and
 * restarts the button's animation from the start; when it ends
 * STAFF_STEP_FADE_OUT_QUIT fades out. */
void PressStaffQuit(StaffRoll *scene, MenuSprite *button) {
    if (scene->inputLocked == 0) {
        scene->inputLocked = 1;
        ActivateButtonAndPlaySound(scene, button, 0U, 1, 0);
        button->timer = 0;
        scene->base.control.flags |= SCENE_CONTROL_LOCKED;
        RestartControlAnimation(button, 8U);
        {
            SceneCallback step;
            step.function = gStaffSteps[STAFF_STEP_FADE_OUT_QUIT].function;
            step.adjust = gStaffSteps[STAFF_STEP_FADE_OUT_QUIT].adjust - SCENE_CALLBACK_ADJUST;
            button->done = step;
        }
    }
}
