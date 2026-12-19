/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NHTTPi_FlushClosedSockets ov030_02247574_usa_recovered_types
#define gNhttpClosedRing target_0225624c
#define gNhttpClosedSockets target_02256254
#define NHTTPi_SocWaitClose target_022470a0
#define NHTTPi_FreeSSL target_02247498
/* NAMES END */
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
