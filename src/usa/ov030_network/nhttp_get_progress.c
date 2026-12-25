#include "wwdiy/dwc_move.h"

/* The other thread changes the running request at any time. */
#define CURRENT ((volatile HttpQueued *)gNhttpCurrent)

/* How far the running request is: the bytes of the body that were received,
 * and the whole length (0 while or when it is not known). Returns 1 while a
 * request is running or waiting. */
int NHTTP_GetProgress(u32 *received, u32 *total)
{
    int result;

    *received = 0;
    *total = 0;
    NHTTPi_lockReqList();
    if (CURRENT != 0) {
        if (CURRENT->request->contentLength != 0) {
            *received = CURRENT->request->response->received;
            *total = CURRENT->request->contentLength == -1 ? 0 : CURRENT->request->contentLength;
        }
        result = 1;
    } else {
        result = gNhttpQueue ? 1 : 0;
    }
    NHTTPi_unlockReqList();
    return result;
}
