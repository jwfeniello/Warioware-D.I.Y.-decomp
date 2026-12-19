/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetCenterGlobals main_020282f0_usa_m2c_sweep_cw12_natural
/* NAMES END */
#include "wwdiy/scene_globals.h"

extern int gSceneGlobals, gSceneGlobalDefaults;
#define GLOBALS ((SceneGlobals *)&gSceneGlobals)
#define DEFAULTS ((SceneGlobalDefaults *)&gSceneGlobalDefaults)

/* The start values of the Center's globals (ov005). */
void ResetCenterGlobals(void) {
    DEFAULTS->unknown24 = 3;
    GLOBALS->unknown7C = 0;
    GLOBALS->unknown24 = 0;
    GLOBALS->unknown74 = 0;
    GLOBALS->unknown28 = 0;
    GLOBALS->unknown6C = 0;
    GLOBALS->unknown03 = 0;
    GLOBALS->unknown09 = 0;
    GLOBALS->unknown34 = 0;
    GLOBALS->unknown5C = 0;
    GLOBALS->unknown54 = 0;
    GLOBALS->unknown18 = 0;
    GLOBALS->unusedB8 = 0;
    GLOBALS->unusedD0 = 0;
    GLOBALS->unusedE0 = 0;
    GLOBALS->unusedFC = 0;
    GLOBALS->unused118 = 0;
}
