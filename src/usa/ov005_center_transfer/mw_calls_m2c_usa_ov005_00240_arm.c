/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadContestTextStep ov005_021eaebc_usa_m2c
#define IsInStore ov005_021ea9f4_usa_m2c
#define OpenWfcSettings ov005_021ea7f0_usa_m2c
#define ReadContestText target_021eaec8
#define RequestSceneMode target_02002298
/* NAMES END */
#include "wwdiy/center_calls.h"
 RequestSceneMode();
 ReadContestText();
extern int gCenterEntry;
#define SCENE_MODE_WFC_SETTINGS 8

/* ReadContestText as a step. */
void ReadContestTextStep(void) {
    ReadContestText();
}

/* Whether the NinSoft Store is open: its own sprites and buttons are
 * loaded then. */
int IsInStore(CenterScene *scene) {
    if ((scene->inStore != 0) && (scene->connection == CENTER_CONNECTION_WFC) &&
        (scene->wfcChoice == CENTER_WFC_STORE)) {
        return 1;
    }
    return 0;
}

/* "WFC Settings": the screen is dark; goes to the settings' scene, which
 * returns to the Wi-Fi menu. */
void OpenWfcSettings(CenterScene *scene) {
    gCenterEntry = CENTER_ENTRY_WFC_SETTINGS;
    RequestSceneMode((int)scene->base.manager, SCENE_MODE_WFC_SETTINGS);
}
