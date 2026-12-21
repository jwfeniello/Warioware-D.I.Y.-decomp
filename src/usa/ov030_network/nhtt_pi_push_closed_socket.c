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
