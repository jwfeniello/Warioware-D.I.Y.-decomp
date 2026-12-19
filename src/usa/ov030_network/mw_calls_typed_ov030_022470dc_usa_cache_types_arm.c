/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NHTTPi_SocConnect ov030_022470dc_usa_cache_types
#define SOC_Connect target_0207a64c
/* NAMES END */
#include "wwdiy/dwc_move.h"

extern int SOC_Connect(int socket, const void *address); /* connects */

/* Connects to a server. Returns 0, or one of NHTTP_SOCKET_*. */
int NHTTPi_SocConnect(HttpRequest *request, int socket, u32 address, int port)
{
    struct {
        s8 length;
        s8 family;
        s16 port;                  /* high byte first */
        u32 address;
    } server;

    int error;
    u16 hostPort;

    hostPort = port;
    server.length = 8;
    server.family = 2;
    server.port = (u8)((int)hostPort >> 8) | ((hostPort << 8) & 0xFF00);
    server.address = address;
    if (SOC_Connect(socket, &server) < 0) {
        if (request->canceled != 0) {
            error = NHTTP_SOCKET_CANCELED;
        } else {
            error = NHTTP_SOCKET_ERROR;
        }
        return error;
    }
    return 0;
}
