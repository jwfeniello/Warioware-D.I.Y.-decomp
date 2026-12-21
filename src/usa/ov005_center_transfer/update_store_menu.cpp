#include "wwdiy/center.h"
class Listener;
typedef void (Listener::*Callback)();
extern "C" {
extern Callback gNoCallback, gCenterStepLeaveStoreMenuOffline;
int CanRunStep(CenterScene *),
    ShowWifiErrorWhenClosed(CenterScene *, Callback offline, Callback retry),
    GetTransferHolder();
void Transfer_RequestOperationCEnabled(int, int), Transfer_RequestOperationBEnabled(int, int);
}

/* Step of the store's menu: watches the connection and lets the two
 * services (storage and download) rest while nothing is asked of them. */
extern "C" void UpdateStoreMenu(CenterScene *scene) {
    if (CanRunStep(scene) &&
        !ShowWifiErrorWhenClosed(scene, gCenterStepLeaveStoreMenuOffline, gNoCallback)) {
        Transfer_RequestOperationCEnabled(GetTransferHolder(), 0);
        Transfer_RequestOperationBEnabled(GetTransferHolder(), 0);
    }
}
