#include "wwdiy/dwc_move.h"

/* Waits until all remembered sockets are closed and frees their SSL work. */
void NHTTPi_FlushClosedSockets(void)
{
    u32 tail;

    tail = gNhttpClosedRing[CLOSED_TAIL];
    if (gNhttpClosedRing[CLOSED_HEAD] == tail) {
        return;
    }
    do {
        NHTTPi_SocWaitClose(0, gNhttpClosedSockets[tail].socket);
        NHTTPi_FreeSSL(gNhttpClosedSockets[gNhttpClosedRing[CLOSED_TAIL]].ssl);
        tail = (gNhttpClosedRing[CLOSED_TAIL] + 1) & CLOSED_SOCKET_MASK;
        gNhttpClosedRing[CLOSED_TAIL] = tail;
    } while (gNhttpClosedRing[CLOSED_HEAD] != tail);
}
