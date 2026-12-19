/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowFactoryMenu ov006_021df47c_usa_OpenProfileSelectionScreen
#define SetControlVisibility target_0200ea20
#define LoadScreenTilemap target_02009380
#define JumpObjectMotionToEnd target_0200e360
#define gSound target_020ca010
#define gNoCallback target_020bfc00
#define SetRomDirectory target_0200136c
#define SetMasterVolume target_0200620c
#define SetProfileControlsVisibility target_021e0dd8
#define SelectFactoryMenuItem target_021e0e64
#define SetSlideOutDown target_0200f53c
#define SaveFactorySettings target_021e044c
#define StartDisplayFade target_02012198
#define gScreens target_020c94f4
#define gBgLayers target_021a0ad0
/* NAMES END */
#include "wwdiy/factory_settings.h"
typedef unsigned char u8;
extern "C" {
/* data_ov006_021e2064 "Menu/Factory"; data_020ca010 the sound manager;
 * data_ov006_021e212c "FactIn.NSCR", data_ov006_021e20bc "FactMenuB.NSCR". */
extern u8 target_021e2064[], gSound[], target_021e212c[], target_021e20bc[];
extern SceneCallback gNoCallback;
void SetRomDirectory(u8 *), SetMasterVolume(u8 *, int, int),
    LoadScreenTilemap(BgLayer *, u8 *, int, int), SetProfileControlsVisibility(FactoryScene *),
    SetControlVisibility(void *, int), SelectFactoryMenuItem(FactoryScene *, int),
    JumpObjectMotionToEnd(void *), SetSlideOutDown(void *, int),
    SaveFactorySettings(FactoryScene *, u8 *), StartDisplayFade(void *, int, int, int, int);
}

/* Shows the menu: the step at the end of each sub-screen's fade
 * (FACTORY_STEP_MENU_AFTER_*). Turns the volume back up, puts the menu
 * tilemaps on sub BG0 and main BG0, shows the menu with the back and OK
 * buttons, selects the current item and fades in. The volatile accesses
 * keep the retail order of the two layer updates. */
extern "C" void ShowFactoryMenu(FactoryScene *scene,
                                                              u8 *control) {
  SetRomDirectory(target_021e2064);
  SetMasterVolume(gSound, FACTORY_MENU_VOLUME, 1);
  volatile ScreenSettings *screens = gScreens;
  volatile ScreenSettings *screens2 = gScreens;
  unsigned layers = screens[SCREEN_SUB].layers;
  layers &= ~FACTORY_LAYER_BG1;
  layers |= SCREEN_LAYER_BG0 | SCREEN_LAYER_BG2;
  screens[SCREEN_SUB].layers = layers;
  unsigned mainLayers = screens2[SCREEN_MAIN].layers;
  screens2[SCREEN_MAIN].layers = mainLayers & ~(SCREEN_LAYER_BG2 | SCREEN_LAYER_BG3);
  LoadScreenTilemap(&gSubBg0, target_021e212c, 0, 0);
  LoadScreenTilemap(&gBgLayers[0], target_021e20bc, 0, 0);
  SetProfileControlsVisibility(scene);
  SetControlVisibility(&scene->titleList, 1);
  SetControlVisibility(&scene->titleSprites[2], 0);
  SetControlVisibility(&scene->menuList, 1);
  SetControlVisibility(&scene->buttonList, 1);
  SetControlVisibility(&scene->buttons[FACTORY_BUTTON_BACK], 1);
  {
    SceneCallback cb = gFactorySteps[FACTORY_STEP_PRESS_BACK_MENU];
    cb.adjust -= SCENE_CALLBACK_ADJUST;
    scene->buttons[FACTORY_BUTTON_BACK].press = cb;
  }
  SetControlVisibility(&scene->buttons[FACTORY_BUTTON_CANCEL], 0);
  SetControlVisibility(&scene->buttons[FACTORY_BUTTON_MIC_BACK], 0);
  SetControlVisibility(&scene->buttons[FACTORY_BUTTON_OK], 1);
  {
    SceneCallback cb = gFactorySteps[FACTORY_STEP_OPEN_ITEM];
    cb.adjust -= SCENE_CALLBACK_ADJUST;
    scene->buttons[FACTORY_BUTTON_OK].press = cb;
  }
  SelectFactoryMenuItem(scene, scene->menuItem);
  JumpObjectMotionToEnd(&scene->menuItems[FACTORY_MENU_CURSOR]);
  SetSlideOutDown(&scene->buttons[FACTORY_BUTTON_OK], FACTORY_BUTTON_OK_Y);
  JumpObjectMotionToEnd(&scene->buttons[FACTORY_BUTTON_OK]);
  SaveFactorySettings(scene, control);
  StartDisplayFade(&scene->fade, FACTORY_FADE_IN, FACTORY_FADE_COLOR, 1, 1);
  scene->fade.done = gNoCallback;
}
