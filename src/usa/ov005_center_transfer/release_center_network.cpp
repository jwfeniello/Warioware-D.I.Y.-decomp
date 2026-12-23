#include "wwdiy/center.h"
extern "C" {
extern int gCenterEntry;
extern unsigned char *gCenterWork, *gCenterCrateHeaders, *gCenterNetworkHeapMemory, *target_021a2b9c, gGameApp[],
    gLid[];
void OperatorDelete_02002878(unsigned char *), FreeHeapLocked(unsigned char *),
    NNS_FndDestroyExpHeap(unsigned char *), DeleteTransferWorker(), DeleteGlobalMpMgr();
}

/* Undoes CreateCenterNetwork when the Center closes for good; also run by
 * LeaveSceneMode. */
extern "C" void ReleaseCenterNetwork() {
    gCenterEntry = CENTER_ENTRY_START;
    if (gCenterWork) {
        OperatorDelete_02002878(gCenterWork);
        gCenterWork = 0;
    }
    if (gCenterCrateHeaders) {
        OperatorDelete_02002878(gCenterCrateHeaders);
        gCenterCrateHeaders = 0;
    }
    if (gCenterNetworkHeapMemory) {                     /* the network libraries' heap */
        NNS_FndDestroyExpHeap(target_021a2b9c);
        if (gCenterNetworkHeapMemory) {
            FreeHeapLocked(gCenterNetworkHeapMemory);
            gCenterNetworkHeapMemory = 0;
        }
    }
    DeleteTransferWorker();                  /* the Wi-Fi worker */
    DeleteGlobalMpMgr();             /* the local wireless manager */
    unsigned char *flags = gLid + 5;
    *flags &= ~8;
    *((unsigned char *)gLid + 5) = *((unsigned char *)gLid + 5) | 128;
    gGameApp[30] = 1;
}
