/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfirmSoundSettings ov006_021dfe78_usa_UpdateSceneControls
#define StartDisplayFade target_02012198
#define ShowButtonStateAndPlaySound target_02037bd4
/* NAMES END */
#include "wwdiy/factory_settings.h"
extern "C" {
void StartDisplayFade(void *, int, int, int, int),
    ShowButtonStateAndPlaySound(FactoryScene *, FactorySprite *, int, int, int);
}

/* Press handler of the sound screen's OK button (FACTORY_STEP_CONFIRM_SOUND):
 * fades back to the menu and keeps the chosen sound mode. */
extern "C" void ConfirmSoundSettings(FactoryScene *scene,
                                                       FactorySprite *button) {
  ShowButtonStateAndPlaySound(scene, button, 0, 1, 0);
  StartDisplayFade(&scene->fade, FACTORY_FADE_OUT, FACTORY_FADE_COLOR, 8, 1);
  {
    SceneCallback callback = gFactorySteps[FACTORY_STEP_MENU_AFTER_SOUND];
    callback.adjust -= SCENE_CALLBACK_ADJUST;
    scene->fade.done = callback;
  }
  scene->savedSoundMode = (scene->soundMode == 1 ? 1 : 0);
}
