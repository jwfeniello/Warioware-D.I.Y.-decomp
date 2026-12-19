/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NHTTPi_allFreeReqQueue ov030_02245f0c_usa_ghidra
#define gNhttpQueue target_0225586c
#define NHTTPi_freeReqQueue target_02245e6c
/* NAMES END */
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
