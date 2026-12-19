/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetShopGlobals main_02028114_usa_m2c_globals_sweep_sp2p4_natural
/* NAMES END */
#include "wwdiy/scene_globals.h"

extern int gSceneGlobals, gSceneGlobalDefaults;
#define GLOBALS ((SceneGlobals *)&gSceneGlobals)
#define DEFAULTS ((SceneGlobalDefaults *)&gSceneGlobalDefaults)

/* The start values of the shop's globals (ov002): the first visit starts at
 * the shop's front. */
void ResetShopGlobals(void) {
    GLOBALS->shopEntryBooth = 0;
    GLOBALS->unknown3C = 0;
    GLOBALS->shopEntryMode = 0;
    DEFAULTS->shopFreshEntry = 1;
    GLOBALS->unknown0B = 0;
    DEFAULTS->unknown02 = 1;
    GLOBALS->unknown0C = 0;
    DEFAULTS->shopView = 1;
    GLOBALS->shopKind = 0;
    GLOBALS->shopBooth = 0;
    GLOBALS->shopOption = 0;
    GLOBALS->shopShelfPage = 0;
    GLOBALS->shopSlot = 0;
    GLOBALS->shopEntryTab = 0;
}
