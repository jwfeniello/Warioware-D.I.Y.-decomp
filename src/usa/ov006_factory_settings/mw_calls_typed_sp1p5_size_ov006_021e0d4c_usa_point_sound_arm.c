/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LeaveFactoryScene ov006_021e0d4c_usa_point_sound
#define gSound target_020ca010
#define ResetMenuSoundState target_02005f8c
#define StartDisplayFade target_02012198
/* NAMES END */
#include "wwdiy/factory_settings.h"

extern unsigned char gSound[];   /* the sound manager */
extern int ResetMenuSoundState(), StartDisplayFade();

/* Leaves the screen (after the menu's back button, OpenSceneAndActivate):
 * fades out, then FACTORY_STEP_END ends the scene. */
void LeaveFactoryScene(FactoryScene *scene, FactorySprite *button) {
    SceneCallback next;
    StartDisplayFade(&scene->fade, FACTORY_FADE_OUT, FACTORY_FADE_COLOR, 1, 1);
    next.function = gFactorySteps[FACTORY_STEP_END].function;
    next.adjust = gFactorySteps[FACTORY_STEP_END].adjust - SCENE_CALLBACK_ADJUST;
    scene->fade.done = next;
    ResetMenuSoundState(gSound, 16);
}
