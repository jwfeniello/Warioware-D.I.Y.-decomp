/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NHTTPi_destroyRequestObject ov030_02246acc_usa_recovered_operand
#define gNhttpFree target_02255858
#define NHTTPi_deleteStrList target_02246a78
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* Frees a request, but not its response. */
int NHTTPi_destroyRequestObject(HttpRequest *request)
{
    NHTTPi_deleteStrList(request->headers);
    NHTTPi_deleteStrList(request->posts);
    if (request->ssl != 0) {
        if (request->ssl->host != 0) {
            gNhttpFree(request->ssl->host);
        }
        gNhttpFree(request->ssl);
    }
    gNhttpFree(request->url);
    gNhttpFree(request);
    return 1;
}
