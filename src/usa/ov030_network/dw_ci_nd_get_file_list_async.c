#include "wwdiy/dwc_move.h"

/* Asks for a part of the server's file list: `count` files from number
 * `offset` on, into `files` (the action is "list" in base64). */
int DWCi_NdGetFileListAsync(NdFileInfo *files, int offset, int count)
{
    char digits[12];
    NdRequest *request;
    HttpRequest *http;
    int offsetLength;
    int countLength;
    int bufferSize;
    char *buffer;
    char *offsetText;
    char *countText;

    bufferSize = count << 8;
    if (bufferSize < 128) {
        bufferSize = 128;
    }
    buffer = gNdAlloc(bufferSize, 4);
    if (buffer == NULL) {
        gNdError = ND_ERROR_MEMORY;
        return 0;
    }
    offsetLength = DWCi_Ndi_intToStr(digits, offset);
    offsetText = gNdAlloc(DWCi_Ndi_getEncodeLenBASE64(offsetLength) + 1, 4);
    if (offsetText == NULL) {
        gNdFree(buffer);
        gNdError = ND_ERROR_MEMORY;
        return 0;
    }
    offsetText[DWCi_Ndi_encodeBASE64(offsetText, digits, offsetLength)] = 0;
    countLength = DWCi_Ndi_intToStr(digits, count);
    countText = gNdAlloc(DWCi_Ndi_getEncodeLenBASE64(countLength) + 1, 4);
    if (countText == NULL) {
        gNdFree(offsetText);
        gNdFree(buffer);
        gNdError = ND_ERROR_MEMORY;
        return 0;
    }
    countText[DWCi_Ndi_encodeBASE64(countText, digits, countLength)] = 0;
    if (nd_setupHttp(&request, &http, str_bGlzdA, buffer, bufferSize, 0) == 0) {
        gNdFree(countText);
        gNdFree(offsetText);
        gNdFree(buffer);
        return 0;
    }
    if (NHTTP_AddPostDataAscii(http, str_offset_ov030, offsetText) != 0 &&
        NHTTP_AddPostDataAscii(http, str_num_022521a8, countText) != 0) {
        request->reason = ND_REASON_LIST;
        request->u.list.files = files;
        request->u.list.offsetText = offsetText;
        request->u.list.countText = countText;
        request->u.list.count = count;
        request->u.list.buffer = buffer;
        if (nd_runHttp(request, http) != 0) {
            return 1;
        }
        gNdFree(countText);
        gNdFree(offsetText);
        gNdFree(buffer);
        return 0;
    }
    gNdFree(countText);
    gNdFree(offsetText);
    gNdFree(buffer);
    nd_freeHttp(request, http);
    gNdError = ND_ERROR_MEMORY;
    return 0;
}
