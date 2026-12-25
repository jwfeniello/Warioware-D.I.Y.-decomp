#include "wwdiy/dwc_move.h"

extern "C" void nd_requestCallback(int status, HttpResponse *response, void *param);

/* Makes a post to the download server: `action` and everything that says who
 * asks. The answer goes into `buffer`; `logData` (at most 64 characters) is
 * for the server's log. Returns 0 on failure, gNdError tells why. */
extern "C" int nd_setupHttp(NdRequest **requestOut, HttpRequest **httpOut, const char *action, void *buffer,
                            int size, const char *logData)
{
    NdRequest *request;
    HttpRequest *http;

    if (DWCi_Ndi_getDSdesc(gNdRomCodeText, gNdUserIdText) == 0) {
        gNdError = ND_ERROR_SYSTEM;
        return 0;
    }
    request = (NdRequest *)gNdAlloc(sizeof(NdRequest), 4);
    if (request == 0) {
        gNdError = ND_ERROR_MEMORY;
        return 0;
    }
    request->callback = gNdCallback;
    request->threadEvent = 0;
    if (DWCi_Ndi_prepareHttpCallback() == 0) {
        gNdFree(request);
        gNdError = ND_ERROR_BUSY;
        return 0;
    }
    http = NHTTP_CreateRequest(gNdUrl, NHTTP_POST, buffer, size, nd_requestCallback, request);
    if (http == 0) {
        DWCi_Ndi_unprepareHttpCallback();
        gNdFree(request);
        gNdError = ND_ERROR_HTTP;
        return 0;
    }
    *requestOut = request;
    *httpOut = http;
    if (NHTTP_SetRootCA(http, gNdRootCa, 1) == 0) goto fail;
    if (NHTTP_AddHeaderField(http, str_User_Agent_02252128, gNdUserAgent) == 0) goto fail;
    if (NHTTP_AddPostDataAscii(http, str_gamecd_02252134, gNdGameCodeText) == 0) goto fail;
    if (NHTTP_AddPostDataAscii(http, str_rhgamecd, gNdRomCodeText) == 0) goto fail;
    if (NHTTP_AddPostDataAscii(http, str_passwd_02252148, gNdPasswordText) == 0) goto fail;
    if (NHTTP_AddPostDataAscii(http, str_token_02252150, gNdToken) == 0) goto fail;
    if (NHTTP_AddPostDataAscii(http, str_userid_02252158, gNdUserIdText) == 0) goto fail;
    if (NHTTP_AddPostDataAscii(http, str_macadr_02252160, gNdMacAddressText) == 0) goto fail;
    if (NHTTP_AddPostDataAscii(http, str_action_02252168, action) == 0) goto fail;
    if (gNdAttrs[0] != 0) {
        if (NHTTP_AddPostDataAscii(http, str_attr1, gNdAttrs[0]) == 0) goto fail;
    }
    if (gNdAttrs[1] != 0) {
        if (NHTTP_AddPostDataAscii(http, str_attr2, gNdAttrs[1]) == 0) goto fail;
    }
    if (gNdAttrs[2] != 0) {
        if (NHTTP_AddPostDataAscii(http, str_attr3, gNdAttrs[2]) == 0) goto fail;
    }
    if (gNdHasApInfo != 0) {
        if (NHTTP_AddPostDataAscii(http, str_apinfo_02252188, gNdApInfoText) == 0) goto fail;
    }
    if (logData != 0) {
        int length = DWCi_Ndi_strlen(logData);
        if (length > 64) {
            gNdError = ND_ERROR_PARAMETER;
            nd_freeHttp(request, http);
            return 0;
        }
        DWCi_Ndi_memclr(gNdLogDataText, 89);
        DWCi_Ndi_encodeBASE64(gNdLogDataText, logData, length);
        if (NHTTP_AddPostDataAscii(http, str_optionallogdata, gNdLogDataText) == 0) goto fail;
    }
    return 1;
fail:
    nd_freeHttp(request, http);
    gNdError = ND_ERROR_MEMORY;
    return 0;
}
