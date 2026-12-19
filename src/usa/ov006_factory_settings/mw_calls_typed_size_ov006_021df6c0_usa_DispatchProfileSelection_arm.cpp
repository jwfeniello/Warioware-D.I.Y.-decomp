/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenSelectedFactoryItem ov006_021df6c0_usa_DispatchProfileSelection
#define ResetMenuSoundState target_02005f8c
#define StartDisplayFade target_02012198
#define ShowButtonStateAndPlaySound target_02037bd4
#define gSound target_020ca010
#define AskEraseAllData target_021e053c
/* NAMES END */
#include "wwdiy/factory_settings.h"
extern "C" {
void ResetMenuSoundState(unsigned char *, int);
void StartDisplayFade(void *, int, int, int, int);
void ShowButtonStateAndPlaySound(FactoryScene *, FactorySprite *, int, int, int);
extern unsigned char gSound[];   /* the sound manager */
void AskEraseAllData(FactoryScene *, FactorySprite *);
}

/* Fades out and then opens the sub-screen of the selected menu item. */
#define FADE_OUT_TO(scene, step) do { \
    StartDisplayFade(&(scene)->fade, FACTORY_FADE_OUT, FACTORY_FADE_COLOR, 8, 1U); \
    SceneCallback next_ = gFactorySteps[step]; \
    next_.adjust -= SCENE_CALLBACK_ADJUST; \
    (scene)->fade.done = next_; } while (0)

/* Press handler of the menu's OK button (FACTORY_STEP_OPEN_ITEM): fades
 * out to the sub-screen of the selected item. The erase item opens its
 * first question at once instead. */
extern "C" void OpenSelectedFactoryItem(FactoryScene *scene,
                                                            FactorySprite *button) {

  unsigned item;

  ShowButtonStateAndPlaySound(scene, button, 0U, 1, 0);
  item = scene->menuItem;
  switch (item) {
  default:
    break;
  case FACTORY_ITEM_NAME:
    FADE_OUT_TO(scene, FACTORY_STEP_OPEN_NAME);
    return;
  case FACTORY_ITEM_BRAND:
    FADE_OUT_TO(scene, FACTORY_STEP_OPEN_BRAND);
    return;
  case FACTORY_ITEM_SOUND:
    FADE_OUT_TO(scene, FACTORY_STEP_OPEN_SOUND);
    return;
  case FACTORY_ITEM_MIC_TEST:
    FADE_OUT_TO(scene, FACTORY_STEP_OPEN_MIC_TEST);
    return;
  case FACTORY_ITEM_ERASE:
    AskEraseAllData(scene, button);
    return;
  case FACTORY_ITEM_MODE_32:
    FADE_OUT_TO(scene, FACTORY_STEP_LEAVE_MODE_32);
    ResetMenuSoundState(gSound, 16);
    return;
  }
}
