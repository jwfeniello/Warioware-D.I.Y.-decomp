typedef unsigned char u8;
#include "wwdiy/shop.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_game_systems.h"

/* A callback of the scene's control, as a C++ pointer to member; storing
 * the null pointer clears both words. */
class ShopSceneControl;
typedef void (ShopSceneControl::*ControlCallback)();


/* Step that waits for the load into work buffer 0 (steps 95 and 97): stops
 * itself once UpdateSaveLoad reports it done. */
extern "C" void StopWhenItemLoaded(ShopScene *, ShopControl *control) {
    if (UpdateSaveLoad(gSaveManager, gSaveWorkBuffer)) {
        *(ControlCallback *)&control->step = 0;
    }
}
