/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NHTTP_GetHeaderField ov030_02246ebc_usa_GetHeaderField
#define gNhttpAlloc target_02255854
#define NHTTPi_loadFromHdrRecvBuf target_02246354
#define gNhttpFree target_02255858
#define NHTTPi_getHeaderValue target_02246db0
#define NHTTPi_strcmp target_0224720c
#define str_HTTPSTATUSCODE_02251ee8 target_02251ee8
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* A header field of a complete response, or the three digits of the status
 * line for "HTTPSTATUSCODE". Returns the length, -1 when there is none; the
 * text is valid until the next call. */
extern "C" int NHTTP_GetHeaderField(HttpResponse *response, const char *label, char **value)
{
    if (!response->complete)
        return -1;
    if (response->field) {
        gNhttpFree(response->field);
        response->field = 0;
    }
    int position;
    int length = NHTTPi_getHeaderValue(response, label, &position);
    if (length >= 0) {
        response->field = (char *)gNhttpAlloc(length + 1, 4);
        response->field[length] = 0;
        NHTTPi_loadFromHdrRecvBuf(response, response->field, position, length);
        *value = response->field;
        return length;
    }
    if (NHTTPi_strcmp(str_HTTPSTATUSCODE_02251ee8, label))
        return -1;
    response->field = (char *)gNhttpAlloc(4, 4);
    response->field[3] = 0;
    NHTTPi_loadFromHdrRecvBuf(response, response->field, 9, 3);
    *value = response->field;
    return 3;
}
