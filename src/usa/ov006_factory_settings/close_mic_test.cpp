#include "wwdiy/factory_settings.h"
extern "C" {
extern SceneCallback gNoCallback;
void StartDisplayFade(void *, int, int, int, int), StopMicInputSampling(FactoryMicInput *),
    CallResetPitchDetector(void *),
    ShowButtonStateAndPlaySound(FactoryScene *, FactorySprite *, int, int, int);
}

/* Press handler of the microphone test's back button (FACTORY_STEP_CLOSE_MIC):
 * stops the meter step, fades back to the menu and stops the microphone. */
extern "C" void CloseMicTest(FactoryScene *scene, FactorySprite *button) {
  ShowButtonStateAndPlaySound(scene, button, 0, 1, 0);
  scene->base.control.step = gNoCallback;
  StartDisplayFade(&scene->fade, FACTORY_FADE_OUT, FACTORY_FADE_COLOR, 8, 1);
  SceneCallback next = gFactorySteps[FACTORY_STEP_MENU_AFTER_MIC];
  next.adjust -= SCENE_CALLBACK_ADJUST;
  scene->fade.done = next;
  StopMicInputSampling(&scene->micInput);
  CallResetPitchDetector(scene->micInput.pitchDetector);
}
