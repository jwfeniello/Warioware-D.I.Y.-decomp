/* CPS: bytes waiting on the socket of the running thread. */
#include "wwdiy/net_stack.h"

extern NetThreadInfo OSi_ThreadInfo;
int CPSi_SslGetLength(CpsSocket *);

/* Number of bytes that can be read now; -1 if none are left and the
 * connection is over. */
int CPS_SocGetLength(void) {
    int length;
    u8 state;
    CpsSocket *socket;

    socket = OSi_ThreadInfo.current->socket;
    if (socket != NULL) {
        if (socket->useSsl != 0) {
            return CPSi_SslGetLength(socket);
        }
        length = socket->receivedLength;
        if ((length != 0) || (state = socket->state, (state == CPS_STATE_ESTABLISHED)) ||
            (state == CPS_STATE_DATAGRAM || state == CPS_STATE_PING)) {
            return length;
        }
        return -1;
    }
    return 0;
}
