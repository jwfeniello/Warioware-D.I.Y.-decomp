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
