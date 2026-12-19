/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UnloadEventScene main_0204e794_usa_cppvirtual
#define FreeHeapLocked target_0200274c
#define ReleaseTilemapCells target_02008dec
#define DestroySceneWidgetResources target_02035ad4
/* NAMES END */
#include "wwdiy/event_script.h"

/* The control's virtual methods up to slot 9, which releases the attached
 * controls. */
struct ControlMethods {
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
extern "C" void FreeHeapLocked(...);
extern "C" void ReleaseTilemapCells(...);
extern "C" void DestroySceneWidgetResources(...);

/* Frees what the tutorial stage loaded: the scene base's resources, the
 * prompt frame, the attached controls and the two sprite files. (The calls
 * without arguments pass on the register their value is already in.) */
extern "C" void UnloadEventScene(EventScene *scene)
{
    DestroySceneWidgetResources();
    ReleaseTilemapCells(&scene->promptFrame);
    ((ControlMethods *)&scene->base.control)->releaseChildren();
    if (scene->spriteSet.files[0] != 0) {
        FreeHeapLocked();
        scene->spriteSet.files[0] = 0;
    }
    if (scene->spriteSet.files[1] == 0) {
        return;
    }
    FreeHeapLocked();
    scene->spriteSet.files[1] = 0;
    return;
}
