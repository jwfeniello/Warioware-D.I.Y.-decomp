/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CloseMicTest ov006_021e023c_usa_CloseSceneMeterControl
#define gNoCallback target_020bfc00
#define ShowControlWithParams target_02012198
#define StopSoundStreamIfActive target_020183dc
#define CallResetPitchDetector target_02017b9c
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "wwdiy/factory_settings.h"
extern "C" {
extern SceneCallback gNoCallback;
void ShowControlWithParams(void *, int, int, int, int), StopSoundStreamIfActive(FactoryMicInput *),
    CallResetPitchDetector(void *),
    ActivateButtonAndPlaySound(FactoryScene *, FactorySprite *, int, int, int);
}

/* Press handler of the microphone test's back button (FACTORY_STEP_CLOSE_MIC):
 * stops the meter step, fades back to the menu and stops the microphone. */
extern "C" void CloseMicTest(FactoryScene *scene, FactorySprite *button) {
  ActivateButtonAndPlaySound(scene, button, 0, 1, 0);
  scene->base.control.step = gNoCallback;
  ShowControlWithParams(&scene->fade, FACTORY_FADE_OUT, FACTORY_FADE_COLOR, 8, 1);
  SceneCallback next = gFactorySteps[FACTORY_STEP_MENU_AFTER_MIC];
  next.adjust -= SCENE_CALLBACK_ADJUST;
  scene->fade.done = next;
  StopSoundStreamIfActive(&scene->micInput);
  CallResetPitchDetector(scene->micInput.pitchDetector);
}
