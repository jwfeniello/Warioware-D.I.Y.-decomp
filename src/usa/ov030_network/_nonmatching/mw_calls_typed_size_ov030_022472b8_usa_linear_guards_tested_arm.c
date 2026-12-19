/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NHTTP_GetProgress ov030_022472b8_usa_linear_guards
#define gNhttpCurrent target_0225585c
#define NHTTPi_lockReqList target_02245f6c
#define gNhttpQueue target_0225586c
#define NHTTPi_unlockReqList target_02245f80
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* How far the running request is: the bytes of the body that were received,
 * and the whole length (0 while or when it is not known). The addresses are
 * numbers here for the sake of the registers. */
void NHTTP_GetProgress(u32 *received, u32 *total)
{
    HttpQueued *current;
    HttpQueued *running;
    u32 length;
    u32 known;

    *received = 0;
    *total = 0;
    NHTTPi_lockReqList();
    current = *(HttpQueued **)(u32)&gNhttpCurrent;
    if (current != 0) {
        if (current->request->contentLength != 0) {
            *received = current->request->response->received;
            running = *(HttpQueued **)(u32)&gNhttpCurrent;
            length = running->request->contentLength;
            if (length != (u32)-1) {
                known = running->request->contentLength;
            }
            *total = length == (u32)-1 ? 0 : known;
        }
    } else {
        if (gNhttpQueue != 0) {
            /* waiting: nothing to tell */
        }
    }
    NHTTPi_unlockReqList();
}
