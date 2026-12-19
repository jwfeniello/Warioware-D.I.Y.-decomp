/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NHTTPi_findReqQueue ov030_02245e14_usa_NHTTPi_findReqQueue
#define gNhttpQueue target_0225586c
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* The waiting request with this ID, or 0. */
HttpQueued *NHTTPi_findReqQueue(int id)
{
    HttpQueued *queued;
    HttpQueued *first;
    HttpQueued *found;
    found = 0;
    queued = gNhttpQueue;
    first = queued;
    if (first) {
        if (queued->id == id)
            found = queued;
        else
            for (queued = queued->next; queued != first; queued = queued->next) {
                if (queued->id == id) {
                    found = queued;
                    break;
                }
            }
    }
    return found;
}
