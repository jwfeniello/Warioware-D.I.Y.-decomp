#include "wwdiy/dwc_move.h"

/* Takes a waiting request out of the queue, frees it and tells its owner that
 * it was canceled. Returns 0 when there is no such request. */
int NHTTPi_freeReqQueue(int id)
{
    HttpQueued *queued;
    HttpRequest *request;
    int found;
    HttpCallback callback;
    HttpResponse *response;
    void *param;

    found = 0;
    queued = NHTTPi_findReqQueue(id);
    if (queued != 0) {
        if (gNhttpQueue != gNhttpQueue->prev) {
            queued->prev->next = queued->next;
            queued->next->prev = queued->prev;
            if (gNhttpQueue == queued) {
                gNhttpQueue = queued->next;
            }
        } else {
            gNhttpQueue = 0;
        }
        request = queued->request;
        callback = request->callback;
        response = request->response;
        param = request->param;
        NHTTPi_destroyRequestObject(request);
        gNhttpFree(queued);
        callback(NHTTP_ERROR_CANCELED, response, param);
        found = 1;
    }
    return found;
}
