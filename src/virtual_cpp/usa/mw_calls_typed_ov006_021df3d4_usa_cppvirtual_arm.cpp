/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseFactoryResources ov006_021df3d4_usa_cppvirtual
#define FreeHeapLocked target_0200274c
#define ReleaseTileBuffer target_02008dec
#define OpenFileOrPanic target_02018384
#define DestroySceneWidgetResources target_02035ad4
#define gMessageBank target_021a2760
#define ReleaseImageBuffer target_01ff8364
#define FreeResourceSlot target_0200c390
#define ReleaseKeyboardSprites target_0203b2e8
/* NAMES END */
#include "wwdiy/factory_settings.h"
typedef unsigned char u8;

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
extern "C" u8 gMessageBank[];
extern "C" void ReleaseImageBuffer(...);
extern "C" void FreeHeapLocked(...);
extern "C" void ReleaseTileBuffer(...);
extern "C" void FreeResourceSlot(...);
extern "C" void OpenFileOrPanic(...);
extern "C" void DestroySceneWidgetResources(...);
extern "C" void ReleaseKeyboardSprites(...);

/* Frees what InitProfileSelectionSceneDisplay loads: the scene base's
 * sprites, the window image and frames, the control's children, the two
 * sprite files, the keyboard's buffers, the microphone stream (probably;
 * OpenFileOrPanic on micInput) and message bank 24. The calls without
 * arguments rely on r0 as the retail code does: DestroySceneWidgetResources
 * gets the scene, FreeHeapLocked the file just tested. */
extern "C" void ReleaseFactoryResources(FactoryScene *scene)

{
  DestroySceneWidgetResources();
  ReleaseImageBuffer(&scene->windowImage);
  ReleaseTileBuffer(scene->windowFrames[0]);
  ReleaseTileBuffer(scene->windowFrames[1]);
  ((SceneControlMethods *)&scene->base.control)->method_9();
  if (scene->sprites.files[0] != 0) {
    FreeHeapLocked();
    scene->sprites.files[0] = 0;
  }
  if (scene->sprites.files[1] != 0) {
    FreeHeapLocked();
    scene->sprites.files[1] = 0;
  }
  ReleaseKeyboardSprites(&scene->keyboard);
  OpenFileOrPanic(&scene->micInput);
  FreeResourceSlot((u8 *)((unsigned)gMessageBank), FACTORY_MESSAGE_BANK);
  return;
}
