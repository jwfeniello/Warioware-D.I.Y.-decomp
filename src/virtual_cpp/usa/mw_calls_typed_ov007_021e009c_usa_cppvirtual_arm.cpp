/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShutdownSceneResources_021e009c ov007_021e009c_usa_cppvirtual
#define FreeHeapLocked target_0200274c
#define DestroySceneWidgetResources target_02035ad4
#define ReleaseTileBuffer target_02008dec
/* NAMES END */
typedef unsigned int u32;
#include "wwdiy/record_player.h"

/* The control's virtual slots (SceneBase.control); slot 9 releases the
 * controls attached to it. */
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
extern "C" void FreeHeapLocked(...);
extern "C" void ReleaseTileBuffer(...);
extern "C" void DestroySceneWidgetResources(...);

/* Releases the scene's resources: the scene base's widget resources, the
 * tile buffer, the controls, and the two sprite files.
 * DestroySceneWidgetResources and FreeHeapLocked are declared without
 * parameters, so no arguments are written; r0 still holds the scene, and
 * then the file pointer just tested, probably their arguments. */
extern "C" void ShutdownSceneResources_021e009c(RecordPlayer *player)

{
  DestroySceneWidgetResources();
  ReleaseTileBuffer(player->tiles);
  ((DispatchSlot9 *)&player->base.control)->method_9();
  if (player->spriteFiles.files[0] != 0) {
    FreeHeapLocked();
    player->spriteFiles.files[0] = 0;
  }
  if (player->spriteFiles.files[1] == 0) {
    return;
  }
  FreeHeapLocked();
  player->spriteFiles.files[1] = 0;
  return;
}
