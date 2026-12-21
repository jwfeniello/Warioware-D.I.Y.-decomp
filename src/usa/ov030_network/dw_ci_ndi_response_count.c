#include "wwdiy/dwc_move.h"

/* The answer to "count": a number. Returns 0 when it makes no sense. */
int DWCi_Ndi_response_count(HttpResponse *response, NdRequest *request)
{
    char *body;
    int size = NHTTP_GetBodyAll(response, &body);
    if (size >= 0) {
        *request->u.count = DWCi_Ndi_strToInt(body, size);
        return *request->u.count >= 0;
    }
    return 0;
}
