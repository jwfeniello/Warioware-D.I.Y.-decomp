/* GameSpy gt2: the short reliable messages of a connection, and the socket
 * that owns the connections. */
#include "wwdiy/net_stack.h"

int ArrayFree();
int TableFree();
int nonport_closesocket();
int SocketShutDown();
int gsimalloc();
int gsifree();
int gti2ConnectionCleanup();
int gti2SendClosedOnSocket();
int NATify_Think();
int TableMapSafe2();
int current_time();
int gti2BeginReliableMessage();
int gti2EndReliableMessage();
int gti2SocketConnectionsThinkMap();

/* Sends an empty message so that the other side sees we are still there.
 * This and the two below return 0 when out of memory. */
int gti2SendKeepAlive(Gt2Connection *connection) {
    int overflow;

    if (gti2BeginReliableMessage(connection, GTI2_MSG_KEEP_ALIVE,
                                 connection->socket->messageOverhead + GTI2_HEADER_SIZE, &overflow) == 0) {
        return 0;
    }
    if (overflow != 0) {
        return 1;
    }
    if (gti2EndReliableMessage(connection) != 0) {
        return 1;
    }
    return 0;
}

/* Tells the other side that we close the connection. */
int gti2SendClose(Gt2Connection *connection) {
    int overflow;

    if (gti2BeginReliableMessage(connection, GTI2_MSG_CLOSE,
                                 connection->socket->messageOverhead + GTI2_HEADER_SIZE, &overflow) == 0) {
        return 0;
    }
    if (overflow != 0) {
        return 1;
    }
    if (gti2EndReliableMessage(connection) != 0) {
        return 1;
    }
    return 0;
}

/* Runs every connection of the socket for this frame; 0 when one of them hit
 * an error and the walk stopped. */
int gti2SocketConnectionsThink(Gt2Socket *socket) {
    int now;

    now = current_time();
    if (TableMapSafe2(socket->connections, gti2SocketConnectionsThinkMap, &now) == 0) {
        return 1;
    }
    return 0;
}

/* Allocates a connection (the return value of the call is passed on). */
void gti2CreateConnectionObject(void) {
    gsimalloc(sizeof(Gt2Connection));
}

/* Host: accepts the connection that a client asked for. */
int gti2SendAccept(Gt2Connection *connection) {
    int overflow;

    if (gti2BeginReliableMessage(connection, GTI2_MSG_ACCEPT,
                                 connection->socket->messageOverhead + GTI2_HEADER_SIZE, &overflow) == 0) {
        return 0;
    }
    if (overflow != 0) {
        return 1;
    }
    if (gti2EndReliableMessage(connection) != 0) {
        return 1;
    }
    return 0;
}

/* NAT type test: handles the answers that arrived (arguments passed on). */
void NatifyThink(void) {
    NATify_Think();
}

/* Frees the connection an entry of the connection table points at. */
void gti2ConnectionFree(Gt2Connection **entry) {
    gti2ConnectionCleanup(*entry);
}

/* Tells the other side that the connection does not exist any more. */
void gti2SendClosed(Gt2Connection *connection) {
    gti2SendClosedOnSocket(connection->socket, connection->ip, connection->port);
}

/* Closes the socket and frees its connections; from inside a callback it only
 * notes that, and the socket goes away when the callback has ended. */
void gti2CloseSocket(Gt2Socket *socket) {
    if (socket->callbackLevel != 0) {
        socket->closePending = 1;
        return;
    }
    nonport_closesocket(socket->socket);
    TableFree(socket->connections);
    ArrayFree(socket->closedConnections);
    gsifree(socket);
    SocketShutDown();
}
