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
