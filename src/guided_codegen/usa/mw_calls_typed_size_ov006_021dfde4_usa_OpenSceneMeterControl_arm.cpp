/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CancelSoundSettings ov006_021dfde4_usa_OpenSceneMeterControl
#define ShowControlWithParams target_02012198
#define SetSoundModeBySetting target_020060b8
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "wwdiy/factory_settings.h"
typedef unsigned char u8;
extern "C" {
extern u8 target_020ca010[];   /* the sound manager */
void ShowControlWithParams(void *, int, int, int, int), SetSoundModeBySetting(u8 *, int),
    ActivateButtonAndPlaySound(FactoryScene *, FactorySprite *, int, int, int);
}

/* Press handler of the sound screen's cancel button
 * (FACTORY_STEP_CANCEL_SOUND): fades back to the menu and returns the sound
 * mode to the saved one. */
extern "C" void CancelSoundSettings(FactoryScene *scene, FactorySprite *button) {
  ActivateButtonAndPlaySound(scene, button, 0, 1, 0);
  ShowControlWithParams(&scene->fade, FACTORY_FADE_OUT, FACTORY_FADE_COLOR, 8, 1);
  SceneCallback next = gFactorySteps[FACTORY_STEP_MENU_AFTER_SOUND_CANCEL];
  next.adjust -= SCENE_CALLBACK_ADJUST;
  scene->fade.done = next;
  int mode = scene->savedSoundMode ? 1 : 0;
  scene->soundMode = mode;
  SetSoundModeBySetting(target_020ca010, mode);
}
