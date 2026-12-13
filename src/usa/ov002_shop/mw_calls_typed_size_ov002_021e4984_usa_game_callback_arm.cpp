/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StopWhenItemLoaded ov002_021e4984_usa_game_callback
#define gSaveManager target_021a2d24
#define UpdateSaveLoad target_0202c054
#define gSaveWorkBuffer target_021a5d24
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/shop.h"

/* A callback of the scene's control, as a C++ pointer to member; storing
 * the null pointer clears both words. */
class ShopSceneControl;
typedef void (ShopSceneControl::*ControlCallback)();

extern "C" unsigned char gSaveManager[];
/* data_021a5d24 = gSaveManager + 0x3000: SaveManager.workBuffers[0]. */
extern "C" unsigned char gSaveWorkBuffer[];
extern "C" int UpdateSaveLoad(void *, void *);

/* Step that waits for the load into work buffer 0 (steps 95 and 97): stops
 * itself once UpdateSaveLoad reports it done. */
extern "C" void StopWhenItemLoaded(ShopScene *, ShopControl *control) {
    if (UpdateSaveLoad(gSaveManager, gSaveWorkBuffer)) {
        *(ControlCallback *)&control->step = 0;
    }
}
