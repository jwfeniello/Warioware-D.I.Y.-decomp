#include "wwdiy/dwc_move.h"

/* The answer to "contents": the file is in the buffer already, only its size
 * is checked. */
int DWCi_Ndi_response_contents(HttpResponse *response, NdRequest *request)
{
    char *body;
    int size;

    size = NHTTP_GetBodyAll(response, &body);
    if (size == request->u.file.size) {
        return 1;
    }
    return 0;
}
