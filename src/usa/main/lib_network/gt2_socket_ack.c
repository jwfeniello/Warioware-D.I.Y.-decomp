/* GameSpy gt2: timers of a connection, and opening a socket. */
#include "wwdiy/gamespy.h"

int gti2CreateSocket(GTI2Socket **socket, const char *localAddress, int outgoingBufferSize,
                     int incomingBufferSize, const void *callbacks, int protocolType);
extern int gti2SendKeepAlive(GTI2Connection *connection);
extern int gti2SendAck(GTI2Connection *connection);

/* Acknowledges received messages after a moment, unless a message of our own
 * did so already. Returns 0 if the connection broke. */
int gti2CheckPendingAck(GTI2Connection *connection, unsigned int now)
{
    if (connection->pendingAck == 0)
        return 1;
    if (now - connection->pendingAckTime > GTI2_PENDING_ACK_TIME &&
        gti2SendAck(connection) == 0)
        return 0;
    return 1;
}

/* Sends something at least every 30 seconds. Returns 0 if the connection
 * broke. */
int gti2CheckKeepAlive(GTI2Connection *connection, unsigned int now)
{
    if (now - connection->lastSend > GTI2_KEEP_ALIVE_TIME &&
        gti2SendKeepAlive(connection) == 0)
        return 0;
    return 1;
}

/* Opens an UDP socket; returns a GT2Result. */
int gt2CreateSocket(GTI2Socket **socket, const char *localAddress, int outgoingBufferSize,
                    int incomingBufferSize, const void *callbacks)
{
    return gti2CreateSocket(socket, localAddress, outgoingBufferSize, incomingBufferSize,
                            callbacks, 0);
}
