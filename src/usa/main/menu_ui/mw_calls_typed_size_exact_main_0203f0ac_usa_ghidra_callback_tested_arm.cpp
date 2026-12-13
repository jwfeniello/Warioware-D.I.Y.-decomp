/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WaitShelfLoad main_0203f0ac_usa_ghidra_callback
#define gSaveManager target_021a2d24
#define UpdateSaveLoad target_0202c054
#define gSaveWorkBuffer target_021a5d24
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;
class CallbackOwner;
typedef void (CallbackOwner::*Callback)(Shelf *);
/* Nonzero when the save manager is idle. */
extern "C" int UpdateSaveLoad(...);
extern "C" u8 gSaveManager[];
/* gSaveManager + 0x3000, SaveManager.workBuffers[0]. */
extern "C" u8 gSaveWorkBuffer[];

/* Shelf loading step while a load runs (SHELF_HANDLER_LOAD_WAIT): once the
 * save manager is idle again, runs the scene's onLoaded and clears the
 * step. */
extern "C" void WaitShelfLoad(Shelf *shelf)
{
    if (!UpdateSaveLoad(gSaveManager, gSaveWorkBuffer))
        return;
    if (*(Callback *)&shelf->onLoaded) {
        CallbackOwner *owner = (CallbackOwner *)shelf->list.receiver;
        if (owner)
            (owner->*(*(Callback *)&shelf->onLoaded))(shelf);
    }
    *(Callback *)&shelf->buttonList.step = 0;
}
