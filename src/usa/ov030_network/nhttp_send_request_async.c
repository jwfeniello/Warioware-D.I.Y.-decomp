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
