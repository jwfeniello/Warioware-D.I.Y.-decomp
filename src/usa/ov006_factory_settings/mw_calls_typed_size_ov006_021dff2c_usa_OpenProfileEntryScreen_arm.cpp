/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenMicTest ov006_021dff2c_usa_OpenProfileEntryScreen
#define SetControlVisibility target_0200ea20
#define LoadScreenTilemap target_02009380
#define gSound target_020ca010
#define str_FactMic_NSCR target_021e217c
#define str_FactSndBack_NSCR target_021e2158
#define str_FactMicEx_NSCR target_021e218c
#define gMessageBank target_021a2760
#define gNoCallback target_020bfc00
#define SetRomDirectory target_0200136c
#define SetMasterVolume target_0200620c
#define HideFactoryLists target_021e0dd8
#define StartDisplayFade target_02012198
#define SetSpriteAnimationIndex target_0200aa2c
#define SetMessageWindowText target_02043ae4
#define StartMicInputSampling target_020183a4
#define ShowButtonStateAndPlaySound target_02037bd4
#define GetMessageString target_0200c3cc
#define gScreens target_020c94f4
#define gSubBg1 target_021a0b34
#define gBgLayers target_021a0ad0
/* NAMES END */
#include "wwdiy/factory_settings.h"
typedef unsigned char u8;
extern "C" {
/* str_Menu_Factory_ov006 "Menu/Factory", data_020ca010 the sound manager,
 * str_FactIn_NSCR "FactIn.NSCR", 021e217c "FactMic.NSCR",
 * 021e2158 "FactSndBack.NSCR", 021e218c "FactMicEx.NSCR". */
extern u8 target_021e2064[], gSound[], target_021e212c[],
    str_FactMic_NSCR[], str_FactSndBack_NSCR[], str_FactMicEx_NSCR[], gMessageBank[];
extern SceneCallback gNoCallback;
void SetRomDirectory(u8 *), SetMasterVolume(u8 *, int, int),
    LoadScreenTilemap(BgLayer *, u8 *, int, int), HideFactoryLists(FactoryScene *),
    SetControlVisibility(void *, int), StartDisplayFade(void *, int, int, int, int),
    SetSpriteAnimationIndex(void *, int), SetMessageWindowText(void *, u8 *),
    StartMicInputSampling(FactoryMicInput *),
    ShowButtonStateAndPlaySound(FactoryScene *, FactorySprite *, int, int, int);
u8 *GetMessageString(u8 *, int);
}

/* Opens the microphone test (FACTORY_STEP_OPEN_MIC_TEST): turns the volume
 * down, shows BG0-BG2 on both screens with the test's tilemaps, the meter
 * and its back button, makes FACTORY_STEP_MIC_METER the scene's step,
 * starts the microphone, clears the level history and fades in. */
extern "C" void OpenMicTest(FactoryScene *scene) {
  SetRomDirectory(target_021e2064);
  SetMasterVolume(gSound, FACTORY_MIC_VOLUME, 1);
  gScreens[SCREEN_SUB].layers |= SCREEN_LAYER_BG0 | FACTORY_LAYER_BG1 | SCREEN_LAYER_BG2;
  gScreens[SCREEN_MAIN].layers |= SCREEN_LAYER_BG0 | SCREEN_LAYER_BG3;
  LoadScreenTilemap(&gSubBg0, target_021e212c, 0, 0);
  LoadScreenTilemap(&gSubBg1, str_FactMic_NSCR, 0, 0);
  LoadScreenTilemap(&gBgLayers[0], str_FactSndBack_NSCR, 0, 0);
  LoadScreenTilemap(&gMainBg3, str_FactMicEx_NSCR, 0, 0);
  HideFactoryLists(scene);
  SetControlVisibility(&scene->titleList, 1);
  SetControlVisibility(&scene->titleSprites[2], 1);
  SetSpriteAnimationIndex(scene->titleSprites[2].image, FACTORY_TITLE_MIC);
  SetControlVisibility(&scene->buttonList, 1);
  SetControlVisibility(&scene->buttons[FACTORY_BUTTON_BACK], 0);
  SetControlVisibility(&scene->buttons[FACTORY_BUTTON_CANCEL], 0);
  SetControlVisibility(&scene->buttons[FACTORY_BUTTON_MIC_BACK], 1);
  {
    SceneCallback cb = gFactorySteps[FACTORY_STEP_CLOSE_MIC];
    cb.adjust -= SCENE_CALLBACK_ADJUST;
    scene->buttons[FACTORY_BUTTON_MIC_BACK].press = cb;
  }
  SetControlVisibility(&scene->buttons[FACTORY_BUTTON_OK], 0);
  SetControlVisibility(&scene->micList, 1);
  {
    SceneCallback cb = gFactorySteps[FACTORY_STEP_MIC_METER];
    cb.adjust -= SCENE_CALLBACK_ADJUST;
    scene->base.control.step = cb;
  }
  SetMessageWindowText(scene->base.messageWindow, GetMessageString(gMessageBank, FACTORY_MSG_MIC_HELP));
  StartMicInputSampling(&scene->micInput);
  for (int i = 0; i < FACTORY_MIC_HISTORY; i++)
    scene->micHistory[i] = 0;
  StartDisplayFade(&scene->fade, FACTORY_FADE_IN, FACTORY_FADE_COLOR, 1, 1);
  scene->fade.done = gNoCallback;
  ShowButtonStateAndPlaySound(scene, &scene->micMeter, 0, 0, 0);
}
