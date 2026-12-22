#include "wwdiy/scene.h"
#include "wwdiy/decls/itcm.h"
#include "wwdiy/decls/main_menu_ui.h"
#include "wwdiy/decls/main_system.h"
// A widget list's virtual slot 9 releases the controls attached to it.
struct ListMethods {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual void method_3();
    virtual void method_4();
    virtual void method_5();
    virtual void method_6();
    virtual void method_7();
    virtual void method_8();
    virtual int release(...);
};
extern "C" void ReleaseTilemapCells(...);
extern "C" void ReleaseMessageWindow(...);

// Frees what the scene base loaded: the message bar's canvases and
// tilemap, the prompt list's controls, the message window, the panel, and
// the two sprite files.
extern "C" void DestroySceneWidgetResources(SceneBase *scene)
{
  ReleaseImageBuffer(&scene->barImages[0]);
  ReleaseImageBuffer(&scene->barImages[1]);
  ReleaseTilemapCells(scene->barTilemap);
  ((ListMethods *)&scene->promptList)->release();
  ReleaseMessageWindow(scene->messageWindow);
  ReleaseTutorialBalloon(scene->panel);
  if (scene->sprites.files[0] != 0) {
    FreeHeapLocked(scene->sprites.files[0]);
    scene->sprites.files[0] = 0;
  }
  if (scene->sprites.files[1] != 0) {
    FreeHeapLocked(scene->sprites.files[1]);
    scene->sprites.files[1] = 0;
  }
}
