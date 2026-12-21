#include "wwdiy/dwc_move.h"

/* Asks how many files the server has for this game (the action is "count" in
 * base64); the number is written to *count. */
int DWCi_NdGetFileListNumAsync(int *count)
{
    NdRequest *request;
    HttpRequest *http;

    if (nd_setupHttp(&request, &http, str_Y291bnQ, gNdCountBuffer, 128, NULL) == 0) {
        return 0;
    }
    request->reason = ND_REASON_COUNT;
    request->u.count = count;
    if (nd_runHttp(request, http) != 0) {
        return 1;
    }
    return 0;
}
