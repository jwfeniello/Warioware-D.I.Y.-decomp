#include "wwdiy/dwc_move.h"

/* Receives into the rest of the response's buffer. */
int NHTTPi_RecvBuf(HttpRequest *request, int socket, int position, int flags)
{
    return NHTTPi_SocRecv(request, socket, request->response->buffer + position,
                          request->response->bufferSize - position, flags);
}

/* The length of `length` bytes as base64. */
int DWCi_Ndi_getEncodeLenBASE64(int length)
{
    return 4 * ((length + 2) / 3);
}
