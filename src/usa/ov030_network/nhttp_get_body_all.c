#include "wwdiy/dwc_move.h"

/* The body of a complete response. Returns its length, -1 without one. */
int NHTTP_GetBodyAll(HttpResponse *response, char **body)
{
    if (!response->complete || !response->received)
        return -1;
    *body = response->buffer;
    return response->received;
}
