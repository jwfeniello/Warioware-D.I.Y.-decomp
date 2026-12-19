/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateStoreMenu ov005_021f1370_usa_OpenTransferPromptOrClearSelection
#define GetTransferContext_020263b8 target_020263b8
#define gNoCallback target_020bfc00
#define CanRunStep target_021fc1d8
#define ShowWifiErrorWhenClosed target_022005a0
#define Transfer_RequestOperationCEnabled target_020267d0
#define Transfer_RequestOperationBEnabled target_020266e4
/* NAMES END */
#include "wwdiy/center.h"
class Listener;
typedef void (Listener::*Callback)();
extern "C" {
extern Callback gNoCallback, gCenterStepLeaveStoreMenuOffline;
int CanRunStep(CenterScene *),
    ShowWifiErrorWhenClosed(CenterScene *, Callback offline, Callback retry),
    GetTransferContext_020263b8();
void Transfer_RequestOperationCEnabled(int, int), Transfer_RequestOperationBEnabled(int, int);
}

/* Step of the store's menu: watches the connection and lets the two
 * services (storage and download) rest while nothing is asked of them. */
extern "C" void UpdateStoreMenu(CenterScene *scene) {
    if (CanRunStep(scene) &&
        !ShowWifiErrorWhenClosed(scene, gCenterStepLeaveStoreMenuOffline, gNoCallback)) {
        Transfer_RequestOperationCEnabled(GetTransferContext_020263b8(), 0);
        Transfer_RequestOperationBEnabled(GetTransferContext_020263b8(), 0);
    }
}
