#include "wwdiy/factory_settings.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_system.h"

extern unsigned char gSound[];   /* the sound manager */

/* Leaves the screen (after the menu's back button, OpenSceneAndActivate):
 * fades out, then FACTORY_STEP_END ends the scene. */
void LeaveFactoryScene(FactoryScene *scene, FactorySprite *button) {
    SceneCallback next;
    StartDisplayFade(&scene->fade, FACTORY_FADE_OUT, FACTORY_FADE_COLOR, 1, 1);
    next.function = gFactorySteps[FACTORY_STEP_END].function;
    next.adjust = gFactorySteps[FACTORY_STEP_END].adjust - SCENE_CALLBACK_ADJUST;
    scene->fade.done = next;
    StopMusic(gSound, 16);
}
