/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NHTTPi_setReqQueue ov030_02245d60_usa_SetRequestQueue
#define gNhttpQueue target_0225586c
#define gNhttpNextId target_02255868
#define gNhttpAlloc target_02255854
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* Puts a request at the end of the queue. Returns its ID, -1 without memory.
 * (Retail loads the variables again at each use.) */
extern "C" int NHTTPi_setReqQueue(HttpRequest *request)
{
#define QUEUE (*(HttpQueued *volatile *)&gNhttpQueue)
#define NEXT_ID (*(volatile int *)&gNhttpNextId)
    int id = -1;
    HttpQueued *queued = (HttpQueued *)gNhttpAlloc(sizeof(HttpQueued), 4);
    if (queued) {
        HttpQueued *first = QUEUE;
        if (!first) {
            queued->prev = queued;
            queued->next = queued;
            QUEUE = queued;
        } else {
            queued->prev = first->prev;
            queued->next = QUEUE;
            QUEUE->prev->next = queued;
            QUEUE->prev = queued;
        }
        int newId = NEXT_ID;
        NEXT_ID = NEXT_ID + 1;
        queued->id = newId;
        queued->request = request;
        queued->socket = -1;
        id = queued->id;
        if (NEXT_ID < 0)
            NEXT_ID = 0;
    }
    return id;
}
