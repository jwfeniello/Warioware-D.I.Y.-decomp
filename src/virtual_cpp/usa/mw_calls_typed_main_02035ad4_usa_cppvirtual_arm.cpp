/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestroySceneWidgetResources main_02035ad4_usa_cppvirtual
#define ReleaseImageBuffer target_01ff8364
#define FreeHeapLocked target_0200274c
#define ReleaseTileBuffer target_02008dec
#define DestroyTextControl target_02043798
#define ReleaseTutorialBalloon target_02044530
/* NAMES END */
#include "wwdiy/scene.h"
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
extern "C" void ReleaseImageBuffer(...);
extern "C" void FreeHeapLocked(void *);
extern "C" void ReleaseTileBuffer(...);
extern "C" void DestroyTextControl(...);
extern "C" void ReleaseTutorialBalloon(...);

// Frees what the scene base loaded: the message bar's canvases and
// tilemap, the prompt list's controls, the message window, the panel, and
// the two sprite files.
extern "C" void DestroySceneWidgetResources(SceneBase *scene)
{
  ReleaseImageBuffer(&scene->barImages[0]);
  ReleaseImageBuffer(&scene->barImages[1]);
  ReleaseTileBuffer(scene->barTilemap);
  ((ListMethods *)&scene->promptList)->release();
  DestroyTextControl(scene->messageWindow);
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
