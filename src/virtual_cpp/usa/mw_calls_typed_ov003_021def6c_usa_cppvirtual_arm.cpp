/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShutdownStudioScene ov003_021def6c_usa_cppvirtual
#define FreeHeapLocked target_0200274c
#define DestroySceneWidgetResources target_02035ad4
#define gMessageBank target_021a2760
#define FreeResourceSlot target_0200c390
/* NAMES END */
#include "wwdiy/diy_studio.h"
typedef unsigned int u32;
typedef unsigned char u8;

/* The scene's control (SceneBase.control): slot 9 releases the controls
 * attached to it. */
struct StudioControl {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual void method_3();
    virtual void method_4();
    virtual void method_5();
    virtual void method_6();
    virtual void method_7();
    virtual void method_8();
    virtual int releaseChildren(...);
};
extern "C" u8 gMessageBank[];
/* Declared without parameters and called without arguments: the compiled
 * code leaves what they take in r0 (the scene for
 * DestroySceneWidgetResources, the file block just tested for
 * FreeHeapLocked). */
extern "C" void FreeHeapLocked(...);
extern "C" void FreeResourceSlot(...);
extern "C" void DestroySceneWidgetResources(...);

/* Frees what InitializeCalendarScene loaded: the scene base's widget
 * resources, the controls attached to the scene, the sprite files and the
 * studio's message bank. */
extern "C" void ShutdownStudioScene(DiyStudio *studio)

{
  DestroySceneWidgetResources();
  ((StudioControl *)(&studio->base.control))->releaseChildren();
  if (studio->sprites.files[0] != 0) {
    FreeHeapLocked();
    studio->sprites.files[0] = 0;
  }
  if (studio->sprites.files[1] != 0) {
    FreeHeapLocked();
    studio->sprites.files[1] = 0;
  }
  FreeResourceSlot((u8 *)((u32)gMessageBank),STUDIO_MESSAGE_BANK);
  return;
}
