/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseCenterNetwork ov005_021e0aa8_usa_ReleaseTransferSceneResources
#define gCenterNetworkHeapMemory target_021a2bb0
#define gLid target_021a2b3c
#define OperatorDelete_02002878 target_02002878
#define gGameApp target_021a2cd4
#define FreeHeapLocked target_0200274c
#define NNS_FndDestroyExpHeap target_02087ebc
#define DestroyWorkerSingleton target_02026358
#define ReleaseGlobalTransferObject target_0201d798
/* NAMES END */
#include "wwdiy/center.h"
extern "C" {
extern int gCenterEntry;
extern unsigned char *gCenterWork, *gCenterCrateHeaders, *gCenterNetworkHeapMemory, *target_021a2b9c, gGameApp[],
    gLid[];
void OperatorDelete_02002878(unsigned char *), FreeHeapLocked(unsigned char *),
    NNS_FndDestroyExpHeap(unsigned char *), DestroyWorkerSingleton(), ReleaseGlobalTransferObject();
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
    DestroyWorkerSingleton();                  /* the Wi-Fi worker */
    ReleaseGlobalTransferObject();             /* the local wireless manager */
    unsigned char *flags = gLid + 5;
    gGameApp[30] = 1;
    *flags &= ~8;
    *((unsigned char *)gLid + 5) |= 128;
}
