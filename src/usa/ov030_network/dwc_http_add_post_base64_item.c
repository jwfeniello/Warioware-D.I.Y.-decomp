#include "wwdiy/dwc_core.h"

extern const char DWC_Http_Add_PostBase64Item_data_0224f5e0[];  /* "%s=" */
extern const char DWC_Http_Add_PostBase64Item_data_0224f5e4[];  /* "&%s=" */
unsigned long strlen(const char *);
int DWCi_Http_ReallocBuffer(HttpWork *, HttpBuffer *, int);
int OS_SNPrintf(char *, u32, const char *, ...);
int EncodeBase64(const void *, unsigned long, char *, u32);

/* Adds a form field to the request's body, its value in Base64. Returns 0,
 * or 1 if there is no memory. */
int DWC_Http_Add_PostBase64Item(HttpWork *http, const char *name, const void *value,
                                unsigned long size)
{
    int encodedLength;
    const char *format;
    HttpBuffer *request = &http->request;
    int length;
    int room;

    if (http->postItems == 0)
        format = DWC_Http_Add_PostBase64Item_data_0224f5e0;
    else
        format = DWC_Http_Add_PostBase64Item_data_0224f5e4;
    http->postItems++;
    encodedLength = EncodeBase64(value, size, 0, 0);
    length = encodedLength + (strlen(format) - 2 + strlen(name));
    room = request->end - request->pos;
    if (length > room) {
        if (DWCi_Http_ReallocBuffer(http, request, length - room + 1) == 0)
            return 1;
        room = request->end - request->pos;
    }
    request->pos += OS_SNPrintf(request->pos, room, format, name);
    if (EncodeBase64(value, size, request->pos, request->end - request->pos - 1) < 0)
        return 1;
    request->pos += encodedLength;
    *request->pos = 0;
    return 0;
}
