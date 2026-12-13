/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FadeOutStaffRollQuit ov011_021e05f8_usa_point_update
#define ResetMenuSoundState target_02005f8c
#define UpdateAnimationTimer target_0200d814
#define ShowControlWithParams target_02012198
/* NAMES END */
#include "wwdiy/staff_roll.h"

extern unsigned char target_020ca010[]; /* data_020ca010, the sound manager */
void ResetMenuSoundState(void *, int);
void UpdateAnimationTimer(void *);
void ShowControlWithParams(void *, int, int, int, unsigned char);

/* STAFF_STEP_FADE_OUT_QUIT, when the quit button's animation ends: resets
 * the button's animation, fades the music out (16) and the screens to
 * black; STAFF_STEP_EXIT_AFTER_QUIT leaves when the fade ends. */
void FadeOutStaffRollQuit(StaffRoll *scene, MenuSprite *button) {
    UpdateAnimationTimer(button->motion);
    ResetMenuSoundState(target_020ca010, 16);
    ShowControlWithParams(&scene->fade, SCENE_FADE_OUT, STAFF_FADE_COLOR, 1, 1);
    {
        SceneCallback step;
        step.function = gStaffSteps[STAFF_STEP_EXIT_AFTER_QUIT].function;
        step.adjust = gStaffSteps[STAFF_STEP_EXIT_AFTER_QUIT].adjust - SCENE_CALLBACK_ADJUST;
        scene->fade.done = step;
    }
}
