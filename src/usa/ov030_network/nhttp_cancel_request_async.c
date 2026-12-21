#include "wwdiy/dwc_move.h"

/* Cancels a request: the running one by shutting its socket down, a waiting
 * one by taking it out of the queue. Returns 0 when it is over already. */
int NHTTP_CancelRequestAsync(int id)
{
    HttpRequest **running;
    int canceled;

    canceled = 0;
    NHTTPi_lockReqList();
    running = &gNhttpCurrent->request;
    if (gNhttpCurrent != 0) {
        if (gNhttpCurrent->id == id && (*running)->canceled == 0) {
            gNhttpCurrent->request->canceled = 1;
            NHTTPi_SocCancel(gNhttpCurrent->request, gNhttpCurrent->socket);
            canceled = 1;
        }
    }
    if (canceled == 0) {
        canceled = NHTTPi_freeReqQueue(id);
    }
    NHTTPi_unlockReqList();
    return canceled;
}
