/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestroySceneBuffers ov027_021df880_usa_cppvirtual
#define FreeHeapLocked target_0200274c
#define DestroySceneWidgetResources target_02035ad4
/* NAMES END */
#include "wwdiy/record_dj.h"

/* The scene's control (SceneBase.control) as a class: virtual slot 9
 * releases the controls attached to it. */
struct DispatchSlot9 {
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
extern "C" void FreeHeapLocked(void *block);
extern "C" void DestroySceneWidgetResources(RecordDj *dj);

/* Frees the screen's resources: the scene base's widget resources, the
 * controls attached to the scene's control, and the two sprite files
 * (RPlay.NCER and RPlay.NANR). Called by the destructors and before the
 * setup. */
extern "C" void DestroySceneBuffers(RecordDj *dj)

{
  DestroySceneWidgetResources(dj);
  ((DispatchSlot9 *)&dj->base.control)->method_9();
  if (dj->spriteFiles.files[0] != 0) {
    FreeHeapLocked(dj->spriteFiles.files[0]);
    dj->spriteFiles.files[0] = 0;
  }
  if (dj->spriteFiles.files[1] == 0) {
    return;
  }
  FreeHeapLocked(dj->spriteFiles.files[1]);
  dj->spriteFiles.files[1] = 0;
  return;
}
