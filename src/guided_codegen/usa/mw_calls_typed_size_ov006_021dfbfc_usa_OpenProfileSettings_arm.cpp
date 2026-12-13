/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenSoundSettings ov006_021dfbfc_usa_OpenProfileSettings
#define SetControlVisibility target_0200ea20
#define LoadScreenTilemap target_02009380
#define SeekControlAnimationToEnd target_0200e360
#define gScreens target_020c94f4
#define LoadTwoResources target_0200136c
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlOffsetY target_0200f53c
#define ShowControlWithParams target_02012198
#define gNoCallback target_020bfc00
#define SetProfileControlsVisibility target_021e0dd8
#define SelectSoundMode target_021e0f88
#define gBgLayers target_021a0ad0
/* NAMES END */
#include "wwdiy/factory_settings.h"
typedef unsigned char u8;
extern "C" {
void LoadTwoResources(u8 *);
void LoadScreenTilemap(BgLayer *, u8 *, int, int);
void SetSpriteAnimationIndex(void *, short);
void SeekControlAnimationToEnd(void *);
int SetControlVisibility(void *, int);
void SetControlOffsetY(void *, int);
void ShowControlWithParams(void *, int, int, int, int);
extern SceneCallback gNoCallback;
void SetProfileControlsVisibility(FactoryScene *);
void SelectSoundMode(FactoryScene *, int);
/* data_ov006_021e2064 "Menu/Factory", 021e212c "FactIn.NSCR",
 * 021e2158 "FactSndBack.NSCR", 021e216c "FactSnd.NSCR". */
extern u8 target_021e2064[];
extern u8 target_021e212c[];
extern u8 target_021e2158[];
extern u8 target_021e216c[];
}

/* Opens the sound screen (FACTORY_STEP_OPEN_SOUND): shows its tilemaps and
 * the two sound modes with the OK and cancel buttons, selects the current
 * mode and fades in. */
extern "C" void OpenSoundSettings(FactoryScene *scene) {

  LoadTwoResources(target_021e2064);
  gScreens[SCREEN_SUB].layers = (gScreens[SCREEN_SUB].layers & ~FACTORY_LAYER_BG1) | (SCREEN_LAYER_BG0 | SCREEN_LAYER_BG2);
  gScreens[SCREEN_MAIN].layers |= SCREEN_LAYER_BG0 | SCREEN_LAYER_BG3;
  LoadScreenTilemap(&gSubBg0, target_021e212c, 0, 0);
  LoadScreenTilemap(&gBgLayers[0], target_021e2158, 0, 0);
  LoadScreenTilemap(&gMainBg3, target_021e216c, 0, 0);
  SetProfileControlsVisibility(scene);
  SetControlVisibility(&scene->titleList, 1);
  SetControlVisibility(&scene->titleSprites[2], 1);
  SetSpriteAnimationIndex(scene->titleSprites[2].image, FACTORY_TITLE_SOUND);
  SetControlVisibility(&scene->soundList, 1);
  SetControlVisibility(&scene->buttonList, 1);
  SetControlVisibility(&scene->buttons[FACTORY_BUTTON_BACK], 0);
  SetControlVisibility(&scene->buttons[FACTORY_BUTTON_CANCEL], 1);
  {
    SceneCallback cancel = gFactorySteps[FACTORY_STEP_CANCEL_SOUND];
    cancel.adjust -= SCENE_CALLBACK_ADJUST;
    scene->buttons[FACTORY_BUTTON_CANCEL].press = cancel;
  }
  SetControlVisibility(&scene->buttons[FACTORY_BUTTON_MIC_BACK], 0);
  SetControlVisibility(&scene->buttons[FACTORY_BUTTON_OK], 1);
  {
    SceneCallback confirm = gFactorySteps[FACTORY_STEP_CONFIRM_SOUND];
    confirm.adjust -= SCENE_CALLBACK_ADJUST;
    scene->buttons[FACTORY_BUTTON_OK].press = confirm;
  }
  SetControlOffsetY(&scene->buttons[FACTORY_BUTTON_OK], FACTORY_BUTTON_OK_Y);
  SelectSoundMode(scene, scene->soundMode);
  SeekControlAnimationToEnd(&scene->soundOptions[2]);
  SeekControlAnimationToEnd(&scene->buttons[FACTORY_BUTTON_OK]);
  ShowControlWithParams(&scene->fade, FACTORY_FADE_IN, FACTORY_FADE_COLOR, 1, 1U);
  scene->fade.done = gNoCallback;
}
