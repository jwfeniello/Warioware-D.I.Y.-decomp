/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NHTTP_SendRequestAsync ov030_02246b44_usa_ast
#define gNhttpError target_02255850
#define NHTTPi_lockReqList target_02245f6c
#define NHTTPi_setReqQueue target_02245d60
#define NHTTPi_kickCommThread target_02246050
#define NHTTPi_unlockReqList target_02245f80
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* Sends a request: puts it into the queue and wakes the thread. Returns its
 * ID, or -1 for one that was sent before, a post without data or without
 * memory. */
int NHTTP_SendRequestAsync(HttpRequest *request)
{
    int id;

    if (request->sent != 0) {
        gNhttpError = NHTTP_ERROR_PARAMETER;
        return -1;
    }
    if (request->method == NHTTP_POST && request->posts == 0) {
        gNhttpError = NHTTP_ERROR_PARAMETER;
        return -1;
    }
    NHTTPi_lockReqList();
    id = NHTTPi_setReqQueue(request);
    if (!(id < 0)) {
        request->sent = 1;
        NHTTPi_kickCommThread();
    } else {
        gNhttpError = NHTTP_ERROR_MEMORY;
    }
    NHTTPi_unlockReqList();
    return id;
}
