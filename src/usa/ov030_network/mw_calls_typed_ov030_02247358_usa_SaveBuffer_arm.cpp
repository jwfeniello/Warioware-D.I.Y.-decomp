/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NHTTPi_SaveBuf ov030_02247358_usa_SaveBuffer
#define gNhttpBuffer target_02256294
#define NHTTPi_memcpy target_022472a0
#define NHTTPi_SocSend target_022471a4
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* Puts data that is to be sent into gNhttpBuffer, and sends the buffer each
 * time it is full. Returns `size`, or what the failed send returned. */
extern "C" int NHTTPi_SaveBuf(HttpRequest *request, int socket, int *used, const void *source, int size)
{
    const u8 *data = (const u8 *)source;
    int left = size;
    while (left > 0) {
        if (request->canceled)
            return -1;
        int n = 1024 - *used;
        if (left <= n)
            n = left;
        NHTTPi_memcpy(gNhttpBuffer + *used, data, n);
        *used += n;
        data += n;
        left -= n;
        if (*used == 1024) {
            int sent = NHTTPi_SocSend(request, socket, gNhttpBuffer, 1024, 0);
            if (sent <= 0)
                return sent;
            *used -= sent;
        }
    }
    return size;
}
