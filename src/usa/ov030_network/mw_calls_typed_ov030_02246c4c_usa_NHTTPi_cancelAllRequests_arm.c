/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NHTTPi_cancelAllRequests ov030_02246c4c_usa_NHTTPi_cancelAllRequests
#define gNhttpCurrent target_0225585c
#define NHTTPi_lockReqList target_02245f6c
#define NHTTPi_SocCancel target_022471f0
#define NHTTPi_allFreeReqQueue target_02245f0c
#define NHTTPi_unlockReqList target_02245f80
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* Cancels the running request and all waiting ones. (Retail loads the
 * variables again at each use.) */
void NHTTPi_cancelAllRequests(void)
{
#define CURRENT (*(HttpQueued *volatile *)&gNhttpCurrent)
#define REQUEST(queued) (*(HttpRequest *volatile *)&(queued)->request)
    HttpQueued *current;
    NHTTPi_lockReqList();
    current = CURRENT;
    if (current && REQUEST(current)->canceled == 0) {
        REQUEST(current)->canceled = 1;
        current = CURRENT;
        NHTTPi_SocCancel(current->request, current->socket);
    }
    NHTTPi_allFreeReqQueue();
    NHTTPi_unlockReqList();
}
