/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NHTTP_DestroyResponse ov030_02246d38_usa_NHTTP_DestroyResponse
#define gNhttpFree target_02255858
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* Frees a response; the buffer for the body stays the caller's. */
void NHTTP_DestroyResponse(HttpResponse *response)
{
    while (response->extraHeader) {
        HttpHeaderBlock *next = response->extraHeader->next;
        gNhttpFree(response->extraHeader);
        response->extraHeader = next;
    }
    if (response->allHeaders)
        gNhttpFree(response->allHeaders);
    if (response->field)
        gNhttpFree(response->field);
    gNhttpFree(response);
}
