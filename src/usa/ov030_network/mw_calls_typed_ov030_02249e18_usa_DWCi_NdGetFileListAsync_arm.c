/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_NdGetFileListAsync ov030_02249e18_usa_DWCi_NdGetFileListAsync
#define gNdFree target_022566b4
#define gNdError target_022566b0
#define gNdAlloc target_022566a0
#define DWCi_Ndi_intToStr target_0224a758
#define DWCi_Ndi_getEncodeLenBASE64 target_02248fb0
#define DWCi_Ndi_encodeBASE64 target_02248fcc
#define NHTTP_AddPostDataAscii target_02245cd0
#define nd_setupHttp target_02249994
#define str_bGlzdA target_0224f120
#define str_offset_ov030 target_022521a0
#define str_num_022521a8 target_022521a8
#define nd_runHttp target_02249d3c
#define nd_freeHttp target_02249968
/* NAMES END */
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
