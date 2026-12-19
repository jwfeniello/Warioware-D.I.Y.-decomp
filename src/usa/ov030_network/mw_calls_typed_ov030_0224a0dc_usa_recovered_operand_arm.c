/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_NdGetFileAsync ov030_0224a0dc_usa_recovered_operand
#define gNdError target_022566b0
#define gNdFree target_022566b4
#define DWCi_Ndi_strlen target_0224a708
#define DWCi_Ndi_getEncodeLenBASE64 target_02248fb0
#define gNdAlloc target_022566a0
#define nd_setupHttp target_02249994
#define str_Y29udGVudHM target_0224f12c
#define DWCi_Ndi_encodeBASE64 target_02248fcc
#define NHTTP_AddPostDataAscii target_02245cd0
#define str_contents target_022521ac
#define nd_runHttp target_02249d3c
#define nd_freeHttp target_02249968
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* Asks for a file of the list, into a buffer that has to be big enough for it
 * (the action is "contents" in base64). */
int DWCi_NdGetFileAsync(NdFileInfo *file, void *buffer, u32 bufferSize, const char *logData)
{
    NdRequest *request;
    HttpRequest *http;
    int nameLength;
    int textLength;
    char *nameText;

    if (bufferSize < file->size) {
        gNdError = ND_ERROR_PARAMETER;
        return 0;
    }
    nameLength = DWCi_Ndi_strlen(file->name);
    if (nameLength > 32) {
        gNdError = ND_ERROR_PARAMETER;
        return 0;
    }
    if (nameLength <= 0) {
        textLength = 0;
    } else {
        textLength = DWCi_Ndi_getEncodeLenBASE64(nameLength);
    }
    nameText = gNdAlloc(textLength + 1, 4);
    if (nameText == NULL) {
        gNdError = ND_ERROR_MEMORY;
        return 0;
    }
    if (nd_setupHttp(&request, &http, str_Y29udGVudHM, buffer, file->size, logData) == 0) {
        gNdFree(nameText);
        return 0;
    }
    if (textLength > 0) {
        nameText[DWCi_Ndi_encodeBASE64(nameText, file->name, nameLength)] = 0;
        if (NHTTP_AddPostDataAscii(http, str_contents, nameText) == 0)
            goto fail;
    }
    request->reason = ND_REASON_FILE;
    request->u.file.nameText = nameText;
    request->u.file.size = file->size;
    if (nd_runHttp(request, http) != 0) {
        return 1;
    }
    gNdFree(nameText);
    return 0;
fail:
    nd_freeHttp(request, http);
    gNdFree(nameText);
    gNdError = ND_ERROR_MEMORY;
    return 0;
}
