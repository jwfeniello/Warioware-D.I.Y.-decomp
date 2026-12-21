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
