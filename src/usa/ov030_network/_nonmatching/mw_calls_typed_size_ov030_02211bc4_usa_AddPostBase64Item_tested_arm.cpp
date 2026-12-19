/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_Http_Add_PostBase64Item ov030_02211bc4_usa_AddPostBase64Item
#define strlen target_020ab40c
#define EncodeBase64 target_0221405c
#define DWC_Http_Add_PostBase64Item_data_0224f5e0 target_0224f5e0
#define DWC_Http_Add_PostBase64Item_data_0224f5e4 target_0224f5e4
#define DWCi_Http_ReallocBuffer target_02211dfc
#define OS_SNPrintf target_02092cfc
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern "C" {
extern char DWC_Http_Add_PostBase64Item_data_0224f5e0[], DWC_Http_Add_PostBase64Item_data_0224f5e4[];  /* "%s=", "&%s=" */
int strlen(char *);
int DWCi_Http_ReallocBuffer(HttpWork *, HttpBuffer *, int);
int OS_SNPrintf(char *, int, char *, ...);
int EncodeBase64(void *, int, char *, int);
}

/* Adds a form field to the request's body, its value in Base64. Returns 0,
 * or 1 if there is no memory. */
extern "C" int DWC_Http_Add_PostBase64Item(HttpWork *http, char *name, void *value, int length) {
    HttpBuffer *request = &http->request;
    char *format = http->postItems ? DWC_Http_Add_PostBase64Item_data_0224f5e4 : DWC_Http_Add_PostBase64Item_data_0224f5e0;
    ++http->postItems;
    int encodedLength = EncodeBase64(value, length, 0, 0);
    int formatLength = strlen(format);
    int nameLength = strlen(name);
    int total = encodedLength + ((formatLength - 2) + nameLength);
    if (total > request->end - request->pos) {
        if (!DWCi_Http_ReallocBuffer(http, request, total - (request->end - request->pos) + 1))
            return 1;
    }
    int written = OS_SNPrintf(request->pos, request->end - request->pos, format, name);
    request->pos += written;
    if (EncodeBase64(value, length, request->pos, request->end - request->pos - 1) < 0)
        return 1;
    request->pos += encodedLength;
    *request->pos = 0;
    return 0;
}
