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
