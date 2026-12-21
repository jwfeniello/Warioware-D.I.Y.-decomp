#include "wwdiy/factory_settings.h"
typedef unsigned char u8;
extern "C" {
extern u8 gSound[];   /* the sound manager */
void StartDisplayFade(void *, int, int, int, int), SetSoundOutputMode(u8 *, int),
    ShowButtonStateAndPlaySound(FactoryScene *, FactorySprite *, int, int, int);
}

/* Press handler of the sound screen's cancel button
 * (FACTORY_STEP_CANCEL_SOUND): fades back to the menu and returns the sound
 * mode to the saved one. */
extern "C" void CancelSoundSettings(FactoryScene *scene, FactorySprite *button) {
  ShowButtonStateAndPlaySound(scene, button, 0, 1, 0);
  StartDisplayFade(&scene->fade, FACTORY_FADE_OUT, FACTORY_FADE_COLOR, 8, 1);
  SceneCallback next = gFactorySteps[FACTORY_STEP_MENU_AFTER_SOUND_CANCEL];
  next.adjust -= SCENE_CALLBACK_ADJUST;
  scene->fade.done = next;
  int mode = scene->savedSoundMode ? 1 : 0;
  scene->soundMode = mode;
  SetSoundOutputMode(gSound, mode);
}
