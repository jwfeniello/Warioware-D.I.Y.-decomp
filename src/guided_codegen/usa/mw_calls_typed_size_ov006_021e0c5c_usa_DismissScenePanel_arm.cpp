/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FinishEraseAllData ov006_021e0c5c_usa_DismissScenePanel
#define gSaveManager target_021a2d24
#define CancelPromptWindow target_020387d4
#define UpdateSaveDayAndMacCheck target_0202b1b0
#define ShowControlWithParams target_02012198
#define ResetMenuSoundState target_02005f8c
/* NAMES END */
#include "wwdiy/factory_settings.h"
#include "wwdiy/save.h"
typedef unsigned char u8;
extern "C" {
extern u8 target_0219f010[], target_020ca010[];   /* see OpenSceneActionPrompt_021e0b70; the sound manager */
extern SaveManager gSaveManager;
void CancelPromptWindow(FactoryScene *), UpdateSaveDayAndMacCheck(SaveManager *),
    ShowControlWithParams(void *, int, int, int, int), ResetMenuSoundState(u8 *, int);
}
#define UNKNOWN_0219F010_D3 0xD3

/* FACTORY_STEP_AFTER_ERASE: closes the prompt, clears the flag set by the
 * erase, refreshes the save's day and console checks and fades out to
 * FACTORY_STEP_RESTART. */
extern "C" void FinishEraseAllData(FactoryScene *scene) {
  CancelPromptWindow(scene);
  target_0219f010[UNKNOWN_0219F010_D3] = 0;
  UpdateSaveDayAndMacCheck(&gSaveManager);
  ShowControlWithParams(&scene->fade, FACTORY_FADE_OUT, FACTORY_FADE_COLOR, 1, 1);
  SceneCallback next = gFactorySteps[FACTORY_STEP_RESTART];
  next.adjust -= SCENE_CALLBACK_ADJUST;
  scene->fade.done = next;
  ResetMenuSoundState(target_020ca010, 16);
}
