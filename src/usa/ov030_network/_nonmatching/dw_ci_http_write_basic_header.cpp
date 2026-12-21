#include "wwdiy/dwc_core.h"

extern "C" {
extern char str_POST_s_HTTP_1_0_Content_type_application_x_www_f[], DWCi_Http_WriteBasicHeader_data_0224f5b4[];
int strlen(char *);
int DWCi_Http_AllocBuffer(HttpWork *, HttpBuffer *, int);
int OS_SNPrintf(char *, int, char *, ...);
}

/* Begins the request's text with the "GET" or "POST" line and the host, in
 * a buffer with 1 KB to spare. Returns 0 or an error. */
extern "C" int DWCi_Http_WriteBasicHeader(HttpWork *http) {
    char *format = http->param.isGet ? DWCi_Http_WriteBasicHeader_data_0224f5b4 : str_POST_s_HTTP_1_0_Content_type_application_x_www_f;
    HttpBuffer *request = &http->request;
    int hostLength = strlen(http->host);
    int formatLength = strlen(format);
    int pathLength = strlen(http->path);
    if (DWCi_Http_AllocBuffer(http, request, hostLength + ((formatLength - 4) + pathLength) + 1024) != 1)
        return HTTP_ERROR_MEMORY;
    int written = OS_SNPrintf(request->pos, request->capacity, format, http->path, http->host);
    request->pos += written;
    return HTTP_ERROR_NONE;
}
