/* CPS: calls that work on the socket of the running thread. */
#include "wwdiy/net_stack.h"

int memmove();
extern NetThreadInfo OSi_ThreadInfo;
extern u32 CPSi_SocWrite2();

/* Makes it a UDP socket. */
void CPS_SocDatagramMode(void) {
    CpsSocket *socket;

    socket = OSi_ThreadInfo.current->socket;
    if (socket == NULL) {
        return;
    }
    socket->state = CPS_STATE_DATAGRAM;
    socket->receivedLength = 0;
}

/* Takes the socket into use: closed, with empty buffers. */
void CPS_SocUse(void) {
    CpsSocket *socket;

    socket = OSi_ThreadInfo.current->socket;
    if (socket == NULL) {
        return;
    }
    socket->thread = OSi_ThreadInfo.current;
    socket->state = CPS_STATE_CLOSED;
    socket->receivedLength = 0;
    socket->outLength = 0;
    socket->udpReadCallback = 0;
}

/* Function that gets each UDP packet as it comes in. */
void CPS_SetUdpCallback(void *callback) {
    CpsSocket *socket;

    socket = OSi_ThreadInfo.current->socket;
    if (socket != NULL) {
        socket->udpReadCallback = callback;
    }
}

/* Sends data, after the bytes kept back earlier. Returns how many bytes of
 * `data` went out; what is left of the old ones moves to the front. */
u32 CPS_SocWrite(u8 *data, u32 length) {
    u8 *rest;
    u32 sent;
    u32 keptNow;
    u32 kept;
    CpsSocket *socket;

    socket = OSi_ThreadInfo.current->socket;
    if (socket != NULL) {
        kept = socket->outLength;
        if (kept != 0) {
            sent = CPSi_SocWrite2(socket->outBuffer, kept, data, length);
            keptNow = socket->outLength;
            if (sent < keptNow) {
                rest = socket->outBuffer;
                memmove(rest, rest + sent, keptNow - sent);
                socket->outLength = socket->outLength - sent;
                return 0U;
            }
            socket->outLength = 0U;
            return sent - keptNow;
        }
        return CPSi_SocWrite2(data, length, NULL, 0U);
    }
    return 0U;
}

/* Sends the bytes that were kept back. */
void CPS_SocFlush(void) {
    u32 length;
    CpsSocket *socket;

    socket = OSi_ThreadInfo.current->socket;
    if (socket != NULL) {
        length = socket->outLength;
        if (length != 0) {
            CPSi_SocWrite2(socket->outBuffer, length, NULL, 0U);
            socket->outLength = 0U;
        }
    }
}
