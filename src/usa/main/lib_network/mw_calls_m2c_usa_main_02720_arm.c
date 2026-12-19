/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gti2SendKeepAlive main_0206e43c_usa_m2c
#define gti2SendClose main_0206e3d8_usa_m2c
#define gti2SocketConnectionsThink main_0206f0d8_usa_m2c
#define gti2CreateConnectionObject main_0206eb88_usa_m2c
#define gti2SendAccept main_0206e2f4_usa_m2c
#define NatifyThink main_0206f7c0_usa_m2c
#define gti2ConnectionFree main_0206e8b0_usa_m2c
#define gti2SendClosed main_0206e718_usa_m2c
#define gti2CloseSocket main_0206eb3c_usa_m2c
#define gti2BeginReliableMessage target_0206dfc4
#define gti2EndReliableMessage target_0206e0b8
#define ArrayFree target_0204f7b8
#define TableFree target_0204fc98
#define nonport_closesocket target_02050014
#define SocketShutDown target_02050660
#define gsimalloc target_020511fc
#define gsifree target_0205122c
#define gti2ConnectionCleanup target_0206c584
#define gti2SendClosedOnSocket target_0206e734
#define NATify_Think target_0206f480
#define TableMapSafe2 target_0204feec
#define current_time target_02050664
#define gti2SocketConnectionsThinkMap target_0206f080
/* NAMES END */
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
