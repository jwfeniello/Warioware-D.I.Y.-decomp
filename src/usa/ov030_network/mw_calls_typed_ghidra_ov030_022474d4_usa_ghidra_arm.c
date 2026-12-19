/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NHTTPi_PushClosedSocket ov030_022474d4_usa_ghidra
#define gNhttpClosedRing target_0225624c
#define gNhttpClosedSockets target_02256254
#define gNhttpClosedSsl target_02256258
#define NHTTPi_SocWaitClose target_022470a0
#define NHTTPi_FreeSSL target_02247498
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* Remembers a closed https socket with its SSL work, which is needed until the
 * socket is really closed. When all places are taken, waits for the oldest. */
void NHTTPi_PushClosedSocket(int socket, HttpSsl **ssl)
{
    u32 next;

    next = (gNhttpClosedRing[CLOSED_HEAD] + 1) & CLOSED_SOCKET_MASK;
    if (next == gNhttpClosedRing[CLOSED_TAIL]) {
        NHTTPi_SocWaitClose(0, gNhttpClosedSockets[gNhttpClosedRing[CLOSED_TAIL]].socket);
        NHTTPi_FreeSSL(gNhttpClosedSsl[gNhttpClosedRing[CLOSED_TAIL]].ssl);
        gNhttpClosedRing[CLOSED_TAIL] = (gNhttpClosedRing[CLOSED_TAIL] + 1) & CLOSED_SOCKET_MASK;
    }
    if (*ssl == 0) {
        return;
    }
    gNhttpClosedSockets[gNhttpClosedRing[CLOSED_HEAD]].socket = socket;
    gNhttpClosedSsl[gNhttpClosedRing[CLOSED_HEAD]].ssl = *ssl;
    *ssl = 0;
    gNhttpClosedRing[CLOSED_HEAD] = next;
}
