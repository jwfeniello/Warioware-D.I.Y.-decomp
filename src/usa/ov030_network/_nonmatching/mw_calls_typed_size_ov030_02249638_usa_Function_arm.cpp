/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define nd_requestCallback ov030_02249638_usa_Function
#define gNdFree target_022566b4
#define DWCi_Ndi_strToInt target_0224a74c
#define NHTTP_GetHeaderField target_02246ebc
#define str_HTTPSTATUSCODE_0225210c target_0225210c
#define NHTTP_GetBodyAll target_02246fc0
#define DWCi_Ndi_strncmp target_0224a714
#define str_returncd_0225211c target_0225211c
#define DWCi_Ndi_decodeBASE64 target_022490c4
#define DWCi_Ndi_response_count target_0224a2ac
#define DWCi_Ndi_response_list target_0224a32c
#define DWCi_Ndi_response_contents target_0224a300
#define DWCi_Ndi_lockGlobal target_0224a5cc
#define gNdRequestId target_022566b8
#define DWCi_Ndi_unlockGlobal target_0224a5e0
#define NHTTP_DestroyResponse target_02246d38
#define DWCi_Ndi_unprepareHttpCallback target_0224a668
#define gNdError target_022566b0
#define DWCi_Ndi_kickThread target_0224a694
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* Retail's order on the stack. */
struct Frame {
    int serverError;
    void *threadEvent;
    NdCallback callback;
    char text[4];
    char *body;
    char *header;
};

/* A download request is over: reads the answer, frees the request and tells
 * the game. The server answers 302 with "returncd=" (base64) when it refuses;
 * that number is handed on. */
extern "C" void nd_requestCallback(int status, HttpResponse *response, void *param)
{
    NdRequest *request = (NdRequest *)param;
    int error;
    Frame f;
    f.callback = request->callback;
    f.threadEvent = request->threadEvent;
    int reason = request->reason;
    f.serverError = -1;
    switch (status) {
    case NHTTP_ERROR_NONE: {
        if (NHTTP_GetHeaderField(response, str_HTTPSTATUSCODE_0225210c, &f.header) != 3) {
            error = ND_ERROR_HTTP;
            break;
        }
        int code = DWCi_Ndi_strToInt(f.header, 3);
        if (code == 302) {
            int found = 0;
            int length = NHTTP_GetBodyAll(response, &f.body);
            if (length < 0) {
                error = ND_ERROR_HTTP;
                break;
            }
            int i = 0;
            while (i < length) {
                int key = i;
                while (f.body[i] != '=' && i < length)
                    i++;
                int keyLength = i - key;
                i++;
                if (keyLength == 8)
                    found = DWCi_Ndi_strncmp(f.body + key, str_returncd_0225211c, 8) == 0;
                int start = i;
                while (f.body[i] != '&' && f.body[i] != '\r' && f.body[i] != 0 && i < length)
                    i++;
                int valueLength = i - start;
                i++;
                if (found) {
                    if (valueLength == 4) {
                        int size = DWCi_Ndi_decodeBASE64(f.text, f.body + start, valueLength);
                        f.text[size] = 0;
                        f.serverError = DWCi_Ndi_strToInt(f.text, size);
                    }
                    break;
                }
            }
            error = f.serverError < 0 ? ND_ERROR_HTTP : ND_ERROR_SERVER;
            break;
        }
        if (code <= 0 || code != 200) {
            error = ND_ERROR_HTTP;
            break;
        }
        switch (reason) {
        case ND_REASON_COUNT:
            error = DWCi_Ndi_response_count(response, request) ? ND_ERROR_NONE : ND_ERROR_HTTP;
            break;
        case ND_REASON_LIST:
            error = DWCi_Ndi_response_list(response, request) ? ND_ERROR_NONE : ND_ERROR_HTTP;
            break;
        case ND_REASON_FILE:
            error = DWCi_Ndi_response_contents(response, request) ? ND_ERROR_NONE : ND_ERROR_HTTP;
            break;
        }
        break;
    }
    case NHTTP_ERROR_BUFFER_FULL:
        error = ND_ERROR_BUFFER_FULL;
        break;
    case NHTTP_ERROR_CANCELED:
        error = ND_ERROR_CANCELED;
        break;
    default:
        error = ND_ERROR_HTTP;
        break;
    }

    switch (reason) {
    case ND_REASON_COUNT:
        break;
    case ND_REASON_LIST:
        if (request->u.list.countText != 0)
            gNdFree(request->u.list.countText);
        if (request->u.list.offsetText != 0)
            gNdFree(request->u.list.offsetText);
        gNdFree(request->u.list.buffer);
        break;
    case ND_REASON_FILE:
        gNdFree(request->u.file.nameText);
        break;
    }
    DWCi_Ndi_lockGlobal();
    gNdRequestId = -1;
    DWCi_Ndi_unlockGlobal();
    NHTTP_DestroyResponse(response);
    gNdFree(request);
    DWCi_Ndi_unprepareHttpCallback();
    if (error != ND_ERROR_NONE)
        gNdError = error;
    if (f.callback != 0)
        f.callback(reason, error, f.serverError);
    if (f.threadEvent != 0)
        DWCi_Ndi_kickThread(f.threadEvent);
}
