/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NHTTPi_RecvBuf ov030_02246454_usa_typed
#define DWCi_Ndi_getEncodeLenBASE64 ov030_02248fb0_usa_typed
#define NHTTPi_SocRecv target_02247158
/* NAMES END */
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
