/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NHTTP_Startup ov030_02245930_usa_return_path
#define gNhttp target_0225584c
#define NHTTPi_exitLockReqList target_02245f68
#define NHTTPi_initLockReqList target_02245f50
#define NHTTPi_createCommThread target_02245f94
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* Starts the HTTP client: its memory, the request queue and the thread that
 * runs the requests. */
int NHTTP_Startup(NetAlloc alloc, NetFree free, int threadPriority)
{
    void *stack;

    gNhttp.alloc = alloc;
    gNhttp.free = free;
    gNhttp.error = NHTTP_ERROR_NONE;
    gNhttp.nextId = 0;
    gNhttp.queue = 0;
    gNhttp.current = 0;
    gNhttp.quit = 0;
    if (NHTTPi_initLockReqList() == 0) {
        gNhttp.error = NHTTP_ERROR_SYSTEM;
        return 0;
    }
    stack = gNhttp.alloc(0x2000, 8);
    gNhttp.stack = stack;
    if (stack == 0) {
        gNhttp.error = NHTTP_ERROR_MEMORY;
        NHTTPi_exitLockReqList();
        return 0;
    }
    if (NHTTPi_createCommThread(threadPriority, stack) == 0) {
        gNhttp.error = NHTTP_ERROR_SYSTEM;
        gNhttp.free(gNhttp.stack);
        NHTTPi_exitLockReqList();
        return 0;
    }
    gNhttp.started = 1;
    return 1;
}
