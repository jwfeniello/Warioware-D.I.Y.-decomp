/* GameSpy gt2: upkeep and end of connections. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gti2ConnectionThink main_0206c470_usa_m2c
#define gti2ConnectionCleanup main_0206c584_usa_m2c
#define gt2Listen main_0206c674_usa_m2c
#define gt2Accept main_0206c680_usa_m2c
#define gt2Reject main_0206c68c_usa_m2c
#define gt2CloseConnectionHard main_0206c918_usa_m2c
#define gti2CloseAllConnectionsHardMap main_0206c928_usa_m2c
#define gt2CloseAllConnectionsHard main_0206c938_usa_m2c
#define ArrayFree target_0204f7b8
#define gsifree target_0205122c
#define gClosingAllConnections target_021cd1d4
#define TableMapSafe target_0204fea4
#define gti2AcceptConnection target_0206c1f4
#define gti2RejectConnection target_0206c250
#define gti2CloseConnection target_0206c4d8
#define gti2Listen target_0206eb80
#define gti2CheckTimeout target_0206c2f0
#define gti2SendRetries target_0206c394
#define gti2CheckPendingAck target_0206c400
#define gti2CheckKeepAlive target_0206c43c
/* NAMES END */
#include "wwdiy/gamespy.h"

void ArrayFree(GSArray *array);
void TableMapSafe(GSHashTable *table, void (*function)(GTI2Connection **, void *), void *data);
void gsifree(void *memory);
int gti2AcceptConnection(GTI2Connection *connection, const void *callbacks);
void gti2RejectConnection(GTI2Connection *connection, const char *message, int length);
void gti2CloseConnection(GTI2Connection *connection, int isHard);
void target_0206c918(GTI2Connection *connection);  /* gt2CloseConnectionHard */
void gti2Listen(GTI2Socket *socket, void *callback);
extern int gti2CheckTimeout(GTI2Connection *connection, unsigned int now);
extern int gti2SendRetries(GTI2Connection *connection, unsigned int now);
extern int gti2CheckPendingAck(GTI2Connection *connection, unsigned int now);
extern int gti2CheckKeepAlive(GTI2Connection *connection, unsigned int now);
extern int gClosingAllConnections;
void target_0206c928(GTI2Connection **connection, void *unused);  /* gti2CloseAllConnectionsHardMap */

/* Everything a connection does on its own. Returns 0 if it broke. */
int gti2ConnectionThink(GTI2Connection *connection, unsigned int now)
{
    if (gti2CheckTimeout(connection, now) == 0)
        return 0;
    if (gti2CheckKeepAlive(connection, now) == 0)
        return 0;
    if (gti2SendRetries(connection, now) == 0)
        return 0;
    if (gti2CheckPendingAck(connection, now) != 0)
        return 1;
    return 0;
}

/* Frees a connection with all it holds. */
void gti2ConnectionCleanup(GTI2Connection *connection)
{
    if (connection->initialMessage != 0)
        gsifree(connection->initialMessage);
    if (connection->incomingBuffer.buffer != 0)
        gsifree(connection->incomingBuffer.buffer);
    if (connection->outgoingBuffer.buffer != 0)
        gsifree(connection->outgoingBuffer.buffer);
    if (connection->incomingMessages != 0)
        ArrayFree(connection->incomingMessages);
    if (connection->outgoingMessages != 0)
        ArrayFree(connection->outgoingMessages);
    if (connection->sendFilters != 0)
        ArrayFree(connection->sendFilters);
    if (connection->receiveFilters != 0)
        ArrayFree(connection->receiveFilters);
    gsifree(connection);
}

/* Lets others connect; the callback decides about each attempt. */
void gt2Listen(GTI2Socket *socket, void *callback)
{
    gti2Listen(socket, callback);
}

int gt2Accept(GTI2Connection *connection, const void *callbacks)
{
    return gti2AcceptConnection(connection, callbacks);
}

void gt2Reject(GTI2Connection *connection, const char *message, int length)
{
    gti2RejectConnection(connection, message, length);
}

/* Closes a connection without waiting for messages on their way. */
void gt2CloseConnectionHard(GTI2Connection *connection)
{
    gti2CloseConnection(connection, 1);
}

void gti2CloseAllConnectionsHardMap(GTI2Connection **connection, void *unused)
{
    target_0206c918(*connection);
}

/* The flag keeps a callback of a closing connection from starting this
 * again. */
void gt2CloseAllConnectionsHard(GTI2Socket *socket)
{
    if (gClosingAllConnections == 1)
        return;
    gClosingAllConnections = 1;
    TableMapSafe(socket->connections, target_0206c928, 0);
    gClosingAllConnections = 0;
}
