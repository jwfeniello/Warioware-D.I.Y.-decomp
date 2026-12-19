/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NHTTP_CancelRequestAsync ov030_02246bd0_usa_ast
#define gNhttpCurrent target_0225585c
#define NHTTPi_lockReqList target_02245f6c
#define NHTTPi_SocCancel target_022471f0
#define NHTTPi_freeReqQueue target_02245e6c
#define NHTTPi_unlockReqList target_02245f80
/* NAMES END */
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
