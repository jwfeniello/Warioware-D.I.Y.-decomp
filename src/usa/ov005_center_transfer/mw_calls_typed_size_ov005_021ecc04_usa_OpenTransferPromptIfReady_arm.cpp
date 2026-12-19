/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateCrateFriendPage ov005_021ecc04_usa_OpenTransferPromptIfReady
#define gNoCallback target_020bfc00
#define ShowWifiErrorWhenClosed target_022005a0
#define CanRunStep target_021fc1d8
/* NAMES END */
#include "wwdiy/center.h"
class Listener;
typedef void (Listener::*Callback)();
extern "C" {
extern Callback gNoCallback;
extern Callback gCenterStepLeaveCrateFriendsOffline;
int ShowWifiErrorWhenClosed(CenterScene *, Callback offline, Callback retry);
int CanRunStep(CenterScene *);
}

/* Step of the friends' page: only watches the connection; when it is lost
 * the error window shows and the page is left. */
extern "C" void UpdateCrateFriendPage(CenterScene *scene) {
    if (CanRunStep(scene))
        ShowWifiErrorWhenClosed(scene, gCenterStepLeaveCrateFriendsOffline, gNoCallback);
}
