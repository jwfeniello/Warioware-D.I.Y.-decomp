#include "wwdiy/dwc_move.h"

/* Cancels every waiting request. */
void NHTTPi_allFreeReqQueue(void)
{
    if (gNhttpQueue == 0) {
        return;
    }
    do {
        NHTTPi_freeReqQueue(gNhttpQueue->id);
    } while (gNhttpQueue != 0);
}
