/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_NdGetFileListNumAsync ov030_02249d9c_usa_m2c_abi_sweep_sp2p4_natural
#define nd_setupHttp target_02249994
#define str_Y291bnQ target_0224f114
#define gNdCountBuffer target_022567fc
#define nd_runHttp target_02249d3c
/* NAMES END */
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
