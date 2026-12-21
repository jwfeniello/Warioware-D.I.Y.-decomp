#include "wwdiy/factory_settings.h"

extern "C" {
void StartSceneBase(FactoryScene *);
void LoadFactorySettings(FactoryScene *);
void InitFactoryDisplay(FactoryScene *);
void ShowFactoryMenu(FactoryScene *, SceneList *);
void SetControlVisibility(void *, int);
}

/* The scene's start: reads the saved name, brand and sound mode, builds
 * the screens and opens the main menu. */
extern "C" void StartFactoryScene(FactoryScene *scene) {
  StartSceneBase(scene);
  LoadFactorySettings(scene);
  InitFactoryDisplay(scene);
  ShowFactoryMenu(scene, &scene->menuList);
}

/* Hides every list of the settings screen, the keyboard and the widget
 * base.widgets[0]; each sub-screen then shows the ones it uses. */
extern "C" void HideFactoryLists(FactoryScene *scene) {
  SetControlVisibility(&scene->menuList, 0);
  SetControlVisibility(&scene->brandList, 0);
  SetControlVisibility(&scene->soundList, 0);
  SetControlVisibility(&scene->micList, 0);
  SetControlVisibility(&scene->buttonList, 0);
  SetControlVisibility(&scene->titleList, 0);
  SetControlVisibility(&scene->keyboard.list, 0);
  SetControlVisibility(&scene->base.widgets[0], 0);
}
