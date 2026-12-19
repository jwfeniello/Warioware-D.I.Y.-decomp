/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenStoreChoice ov005_021f1684_usa_SelectTransferModeCallback
#define gNoCallback target_020bfc00
#define SetPage target_021fbcd8
#define StartCenterFadeIn target_02202800
/* NAMES END */
#include "wwdiy/center.h"
struct Screen;
typedef void (Screen::*Callback)();
extern "C" {
extern Callback gNoCallback, gCenterSteps[];
void SetPage(CenterScene *, Callback page, int first),
    StartCenterFadeIn(CenterScene *, Callback done);
}

/* Behind the dark screen: opens the store's shelves or the challenge. */
extern "C" void OpenStoreChoice(CenterScene *scene) {
    Callback page = gNoCallback;
    int choice = scene->storeChoice;
    switch (choice) {
    case 0:
        page = gCenterSteps[CENTER_STEP_SHOW_STORE_SHELF_3];
        break;
    case 1:
        page = gCenterSteps[CENTER_STEP_SHOW_CHALLENGE_PAGE_3];
        break;
    }
    SetPage(scene, page, 1);
    StartCenterFadeIn(scene, gNoCallback);
}
