#include "wwdiy/center.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_lib_network.h"
#include "wwdiy/decls/ov005_center_transfer.h"
#define NETWORK_HEAP_BYTES 0x4B000
#define CENTER_WORK_BYTES 0x15DCC
extern int OperatorDelete_02002878();
extern int GetOrCreateMpMgr();
extern int GetOrCreateTransferWorker();
extern int NNS_FndSetAllocModeForExpHeap();
extern int target_021a2b9c;                /* the network heap's handle (AllocateSceneMemory) */
extern int gCenterNetworkHeapMemory;                /* its memory */
extern int ReleaseScreenTilemaps();
extern int ConstructCenterWork();
extern void *gCenterWork;
int AllocWithFlags();
void *OperatorNew();

/* Stores a CenterLink in its holder and deletes the one before. */
void ReplaceCenterLink(void **holder, void *link) {
    void *old;

    old = *holder;
    if (old == link) {
        return;
    }
    if (old != 0) {
        DestructCenterLink(old);
        OperatorDelete_02002878(old);
    }
    *holder = link;
}

/* Called by the scene factory before it builds CCenter: makes what outlives
 * the screen while a product is tried, unless it is still there: the local
 * wireless manager (gMpMgr), the Wi-Fi worker, gCenterWork, the headers of
 * a crate and the heap of the network libraries. */
void CreateCenterNetwork(void) {
    int memory;
    int heap;
    void *work;

    ReleaseScreenTilemaps();
    GetOrCreateMpMgr();
    GetOrCreateTransferWorker();
    if (gCenterWork == 0) {
        work = OperatorNew(CENTER_WORK_BYTES);
        if (work != 0) {
            work = ConstructCenterWork();
        }
        gCenterWork = work;
    }
    if (gCenterCrateHeaders == 0) {
        gCenterCrateHeaders = OperatorNew(CENTER_CRATE_HEADERS_SIZE);
    }
    if (gCenterNetworkHeapMemory == 0) {
        memory = AllocWithFlags(NETWORK_HEAP_BYTES, 0);
        gCenterNetworkHeapMemory = memory;
        heap = NNS_FndCreateExpHeapEx(memory, NETWORK_HEAP_BYTES, 0);
        target_021a2b9c = heap;
        NNS_FndSetAllocModeForExpHeap(heap, 1);
    }
    ReleaseScreenTilemaps();
}
