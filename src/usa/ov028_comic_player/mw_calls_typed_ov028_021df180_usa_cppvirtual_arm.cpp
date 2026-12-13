/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseComicPlayerResources ov028_021df180_usa_cppvirtual
#define FreeHeapLocked target_0200274c
#define ReleaseImageBuffer target_01ff8364
#define FreeDynamicBuffer target_020079c0
#define ReleaseTileBuffer target_02008dec
#define DestroySceneWidgetResources target_02035ad4
/* NAMES END */
#include "wwdiy/comic_player.h"

/* The scene control's virtual functions; slot 9 releases its children. */
struct SceneControlMethods {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual void method_3();
    virtual void method_4();
    virtual void method_5();
    virtual void method_6();
    virtual void method_7();
    virtual void method_8();
    virtual int method_9(...);
};
extern "C" void ReleaseImageBuffer(...);
extern "C" void FreeHeapLocked(...);
extern "C" void FreeDynamicBuffer(...);
extern "C" void ReleaseTileBuffer(...);
extern "C" void DestroySceneWidgetResources(...);

/* Frees what the display setup loads: the scene base's sprites, the
 * canvas, its frame, the palette file, the control's children, the two
 * sprite files and the two font files. */
extern "C" void ReleaseComicPlayerResources(ComicPlayer *scene)

{
  DestroySceneWidgetResources(scene);
  ReleaseImageBuffer(&scene->canvas);
  ReleaseTileBuffer(scene->frameTilemap);
  FreeDynamicBuffer(&scene->palette);
  ((SceneControlMethods *)&scene->base.control)->method_9();
  if (scene->sprites.files[0] != 0) {
    FreeHeapLocked(scene->sprites.files[0]);
    scene->sprites.files[0] = 0;
  }
  if (scene->sprites.files[1] != 0) {
    FreeHeapLocked(scene->sprites.files[1]);
    scene->sprites.files[1] = 0;
  }
  if (scene->font16File != 0) {
    FreeHeapLocked(scene->font16File);
    scene->font16File = 0;
  }
  if (scene->font24File == 0) {
    return;
  }
  FreeHeapLocked(scene->font24File);
  scene->font24File = 0;
  return;
}
