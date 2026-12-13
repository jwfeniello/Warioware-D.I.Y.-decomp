/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FadeOutStaffRollQuit ov011_021e05f8_usa_point_update
#define gSound target_020ca010
#define ResetMenuSoundState target_02005f8c
#define ClearMotion target_0200d814
#define StartDisplayFade target_02012198
/* NAMES END */
#include "wwdiy/staff_roll.h"

extern unsigned char gSound[]; /* data_020ca010, the sound manager */
void ResetMenuSoundState(void *, int);
void ClearMotion(void *);
void StartDisplayFade(void *, int, int, int, unsigned char);

/* STAFF_STEP_FADE_OUT_QUIT, when the quit button's animation ends: resets
 * the button's animation, fades the music out (16) and the screens to
 * black; STAFF_STEP_EXIT_AFTER_QUIT leaves when the fade ends. */
void FadeOutStaffRollQuit(StaffRoll *scene, MenuSprite *button) {
    ClearMotion(button->motion);
    ResetMenuSoundState(gSound, 16);
    StartDisplayFade(&scene->fade, SCENE_FADE_OUT, STAFF_FADE_COLOR, 1, 1);
    {
        SceneCallback step;
        step.function = gStaffSteps[STAFF_STEP_EXIT_AFTER_QUIT].function;
        step.adjust = gStaffSteps[STAFF_STEP_EXIT_AFTER_QUIT].adjust - SCENE_CALLBACK_ADJUST;
        scene->fade.done = step;
    }
}
