#include "wwdiy/dwc_core.h"

void memmove();
extern s8 gHttpBlankLine;
extern s8 DWC_Http_Add_HeaderItem_data_0224f5d4;       /* "%s: %s\r\n" */
s32 OS_SNPrintf();
s32 DWCi_Http_ReallocBuffer();
char *strstr();
u32 strlen();

/* Inserts a line at the end of the request's header. Returns 0, or 1 if
 * there is no memory. */
s32 DWC_Http_Add_HeaderItem(HttpWork *http, const char *name, const char *value) {
    s32 room;
    s32 lineLength;
    char *headerEnd;
    char overwritten;
    char *insertAt;
    u32 valueLength;
    u32 formatLength;
    HttpBuffer *request;

    request = &http->request;
    valueLength = strlen(value);
    formatLength = strlen(&DWC_Http_Add_HeaderItem_data_0224f5d4);
    lineLength = valueLength + ((formatLength - 4) + strlen(name));
    room = request->end - request->pos;
    if (((s32) (lineLength + 1) > room) && (DWCi_Http_ReallocBuffer(http, request, (lineLength - room) + 1) == 0)) {
        return 1;
    }
    headerEnd = strstr(request->base, &gHttpBlankLine);
    insertAt = headerEnd + 2;
    overwritten = headerEnd[2];        /* by the 0 that ends the line */
    memmove(&insertAt[lineLength], insertAt, strlen(insertAt) + 1);
    insertAt[OS_SNPrintf(insertAt, lineLength + 1, &DWC_Http_Add_HeaderItem_data_0224f5d4, (u32) name, value)] = overwritten;
    request->pos = request->pos + lineLength;
    return 0;
}
