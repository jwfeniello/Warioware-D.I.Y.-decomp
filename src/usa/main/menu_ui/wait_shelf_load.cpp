#include "wwdiy/menu_ui.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_game_systems.h"
typedef unsigned char u8;
class CallbackOwner;
typedef void (CallbackOwner::*Callback)(Shelf *);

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
