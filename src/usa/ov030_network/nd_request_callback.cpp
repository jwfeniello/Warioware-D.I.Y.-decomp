#include "wwdiy/dwc_move.h"

/* A download request is over: reads the answer, frees the request and tells
 * the game. The server answers 302 with "returncd=" (base64) when it refuses;
 * that number is handed on. */
extern "C" void nd_requestCallback(int status, HttpResponse *response, void *param)
{
    NdRequest *request = (NdRequest *)param;
    char *header;
    char *body;
    char text[4];
    int error;
    int reason;
    NdCallback callback;
    void *threadEvent;
    int serverError;

    callback = request->callback;
    threadEvent = request->threadEvent;
    reason = request->reason;
    serverError = -1;
    switch (status) {
    case NHTTP_ERROR_NONE: {
        if (NHTTP_GetHeaderField(response, str_HTTPSTATUSCODE_0225210c, &header) != 3) {
            error = ND_ERROR_HTTP;
            break;
        }
        int code = DWCi_Ndi_strToInt(header, 3);
        if (code == 302) {
            int found = 0;
            int length = NHTTP_GetBodyAll(response, &body);
            if (length < 0) {
                error = ND_ERROR_HTTP;
                break;
            }
            int i = 0;
            while (i < length) {
                int key = i;
                while (body[i] != '=' && i < length)
                    i++;
                int keyLength = i - key;
                i++;
                if (keyLength == 8)
                    found = DWCi_Ndi_strncmp(body + key, str_returncd_0225211c, 8) == 0;
                int start = i;
                while (body[i] != '&' && body[i] != '\r' && body[i] != 0 && i < length)
                    i++;
                int valueLength = i - start;
                i++;
                if (found) {
                    if (valueLength == 4) {
                        int size = DWCi_Ndi_decodeBASE64(text, body + start, valueLength);
                        text[size] = 0;
                        serverError = DWCi_Ndi_strToInt(text, size);
                    }
                    break;
                }
            }
            error = serverError < 0 ? ND_ERROR_HTTP : ND_ERROR_SERVER;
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
    case NHTTP_ERROR_CANCELED:
        error = ND_ERROR_CANCELED;
        break;
    case NHTTP_ERROR_BUFFER_FULL:
        error = ND_ERROR_BUFFER_FULL;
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
    if (callback != 0)
        callback(reason, error, serverError);
    if (threadEvent != 0)
        DWCi_Ndi_kickThread(threadEvent);
}
