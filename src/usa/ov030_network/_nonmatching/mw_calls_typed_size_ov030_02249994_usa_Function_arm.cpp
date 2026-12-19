/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define nd_setupHttp ov030_02249994_usa_Function
#define NHTTP_AddPostDataAscii target_02245cd0
#define gNdError target_022566b0
#define gNdAttrs target_022566bc
#define gNdLogDataText target_022567a0
#define nd_requestCallback target_02249638
#define gNdRomCodeText target_0225677c
#define gNdUserIdText target_02256788
#define gNdFree target_022566b4
#define nd_freeHttp target_02249968
#define DWCi_Ndi_getDSdesc target_02249588
#define gNdAlloc target_022566a0
#define gNdCallback target_022566ac
#define DWCi_Ndi_prepareHttpCallback target_0224a620
#define NHTTP_CreateRequest target_022464ec
#define gNdUrl target_022566a4
#define DWCi_Ndi_unprepareHttpCallback target_0224a668
#define NHTTP_SetRootCA target_02245d44
#define gNdRootCa target_02252108
#define NHTTP_AddHeaderField target_02245cac
#define str_User_Agent_02252128 target_02252128
#define gNdUserAgent target_0225671c
#define str_gamecd_02252134 target_02252134
#define gNdGameCodeText target_022566c8
#define str_rhgamecd target_0225213c
#define str_passwd_02252148 target_02252148
#define gNdPasswordText target_02256700
#define str_token_02252150 target_02252150
#define gNdToken target_0225669c
#define str_userid_02252158 target_02252158
#define str_macadr_02252160 target_02252160
#define gNdMacAddressText target_022566d4
#define str_action_02252168 target_02252168
#define str_attr1 target_02252170
#define str_attr2 target_02252178
#define str_attr3 target_02252180
#define gNdHasApInfo target_02256698
#define str_apinfo_02252188 target_02252188
#define gNdApInfoText target_022566e8
#define DWCi_Ndi_strlen target_0224a708
#define DWCi_Ndi_memclr target_0224a720
#define DWCi_Ndi_encodeBASE64 target_02248fcc
#define str_optionallogdata target_02252190
/* NAMES END */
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
