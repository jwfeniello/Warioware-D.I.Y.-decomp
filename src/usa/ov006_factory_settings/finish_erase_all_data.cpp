#include "wwdiy/factory_settings.h"
#include "wwdiy/save.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_menu_ui.h"
#include "wwdiy/decls/main_system.h"
typedef unsigned char u8;
extern "C" {
extern u8 target_0219f010[], gSound[];   /* see OpenSceneActionPrompt_021e0b70; the sound manager */
extern SaveManager gSaveManager;
void UpdateSaveDayAndMacCheck(SaveManager *);
}
#define UNKNOWN_0219F010_D3 0xD3

/* FACTORY_STEP_AFTER_ERASE: closes the prompt, clears the flag set by the
 * erase, refreshes the save's day and console checks and fades out to
 * FACTORY_STEP_RESTART. */
extern "C" void FinishEraseAllData(FactoryScene *scene) {
  CancelPromptWindow(scene);
  target_0219f010[UNKNOWN_0219F010_D3] = 0;
  UpdateSaveDayAndMacCheck(&gSaveManager);
  StartDisplayFade(&scene->fade, FACTORY_FADE_OUT, FACTORY_FADE_COLOR, 1, 1);
  SceneCallback next = gFactorySteps[FACTORY_STEP_RESTART];
  next.adjust -= SCENE_CALLBACK_ADJUST;
  scene->fade.done = next;
  StopMusic(gSound, 16);
}
