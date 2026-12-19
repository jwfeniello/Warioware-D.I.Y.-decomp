/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateStoreMenuOk ov005_021f1550_usa_m2c
#define SetFooterButton target_0220185c
#define IsStoreClosed target_021efa54
/* NAMES END */
#include "wwdiy/center.h"
void SetFooterButton();
extern CenterWork *gCenterWork;
int IsStoreClosed();

/* OK in the store's menu works when there is something behind the choice:
 * games, or an open challenge. */
void UpdateStoreMenuOk(CenterScene *scene, int atOnce) {
    int enabled;

    if (IsStoreClosed() == 0) {
        enabled = 1;
    } else {
        enabled = 0;
    }
    if (scene->storeChoice == 1) {
        if (gCenterWork->store.contestCount > 0) {
            enabled = 1;
        } else {
            enabled = 0;
        }
    }
    SetFooterButton(scene, CENTER_BUTTON_STORE_OK, enabled, atOnce);
}
