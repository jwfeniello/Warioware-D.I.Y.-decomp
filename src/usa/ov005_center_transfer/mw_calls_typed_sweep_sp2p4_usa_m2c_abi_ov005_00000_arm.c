/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReplaceCenterLink ov005_021dfba8_usa_m2c_abi_sweep_sp2p4_natural
#define CreateCenterNetwork ov005_021e09f0_usa_m2c_abi_sweep_sp2p4_natural
#define gCenterNetworkHeapMemory target_021a2bb0
#define ReleaseScreenTilemaps target_021deb3c
#define OperatorNew target_02002840
#define OperatorDelete_02002878 target_02002878
#define GetOrCreateChannelManager target_0201d754
#define GetOrCreateTransferWorker target_02026318
#define NNS_FndSetAllocModeForExpHeap target_02087f34
#define ConstructCenterWork target_021ded54
#define DestructCenterLink target_021dfb78
#define AllocWithFlags target_02002730
#define NNS_FndCreateExpHeapEx target_02087e84
/* NAMES END */
#include "wwdiy/center.h"
#define NETWORK_HEAP_BYTES 0x4B000
#define CENTER_WORK_BYTES 0x15DCC
extern int OperatorDelete_02002878();
extern int GetOrCreateChannelManager();
extern int GetOrCreateTransferWorker();
extern int NNS_FndSetAllocModeForExpHeap();
extern int target_021a2b9c;                /* the network heap's handle (AllocateSceneMemory) */
extern int gCenterNetworkHeapMemory;                /* its memory */
extern int ReleaseScreenTilemaps();
extern int ConstructCenterWork();
extern int DestructCenterLink();
extern void *gCenterWork;
extern void *gCenterCrateHeaders;
int AllocWithFlags();
int NNS_FndCreateExpHeapEx();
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
    GetOrCreateChannelManager();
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
