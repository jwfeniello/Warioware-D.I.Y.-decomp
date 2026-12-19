/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define strzcpy main_02069ec4_usa_call
#define gpiSetError main_0206a23c_usa_call
#define BucketSet main_0206a370_usa_call
#define DoGet main_0206a7e0_usa_body
#define gti2GetBufferFreeSpace main_0206b91c_usa
#define gti2BufferWriteByte main_0206b92c_usa_body
#define gti2NewOutgoingConnection main_0206c0ec_usa_call
#define gti2NewIncomingConnection main_0206c11c_usa_call
#define gti2ConnectionSendData main_0206c2a8_usa_call
#define gt2CloseSocket main_0206c62c_usa_call
#define gt2Think main_0206c644_usa_call
#define gt2GetConnectionState main_0206c97c_usa_body
#define gt2GetRemoteIP main_0206c9a4_usa_call
#define gt2GetRemotePort main_0206c9ac_usa
#define gt2GetLocalIP main_0206c9b4_usa_call
#define gt2GetLocalPort main_0206c9bc_usa
#define gt2GetOutgoingBufferSize main_0206c9c4_usa
#define gt2GetOutgoingBufferFreeSpace main_0206c9cc_usa
#define gt2GetSocketSOCKET main_0206c9dc_usa_call
#define gt2SetUnrecognizedMessageCallback main_0206c9e4_usa
#define gt2SetConnectionData main_0206c9ec_usa
#define gt2GetConnectionData main_0206c9f4_usa
#define gti2SNDiff main_0206ca30_usa
#define gti2ConnectionMemoryError main_0206cae8_usa_call
#define gti2NewSocketConnection target_0206eb98
#define current_time target_02050664
#define DoSet target_0206a764
#define DoFind target_0206a800
#define gt2CloseAllConnectionsHard target_0206c938
#define gti2ConnectionError target_0206ca40
#define gti2ReceiveMessages target_0206ddcc
#define gti2SendClosed target_0206e718
#define gti2CloseSocket target_0206eb3c
#define gti2SocketSend target_0206ee6c
#define gti2SocketConnectionsThink target_0206f0d8
#define gti2FreeClosedConnections target_0206f114
#define strncpy target_020ab4f0
/* NAMES END */
/* GameSpy: string copy and error of GP, buckets of gstats, and the public and
 * some internal functions of gt2. */
#include "wwdiy/gamespy.h"

extern unsigned int current_time(void);
extern char *target_02069ec4(char *destination, const char *source, int size);  /* strzcpy */
extern int DoSet(GSBucket *bucket, const void *value);
extern GSBucket *DoFind(void *buckets, const char *name);
extern void gt2CloseAllConnectionsHard(GTI2Socket *socket);
extern int gti2ConnectionError(GTI2Connection *connection, int result, int reason);
extern int gti2ReceiveMessages(GTI2Socket *socket);
extern int gti2SendClosed(GTI2Connection *connection);
extern void gti2CloseSocket(GTI2Socket *socket);
extern int gti2NewSocketConnection(GTI2Socket *socket, GTI2Connection **connection,
                                   unsigned int ip, unsigned short port);
extern int gti2SocketSend(GTI2Socket *socket, unsigned int ip, unsigned short port,
                          const char *data, int length);
extern int gti2SocketConnectionsThink(GTI2Socket *socket);
extern void gti2FreeClosedConnections(GTI2Socket *socket);
extern char *strncpy(char *destination, const char *source, unsigned int size);

/* Copies a text that always ends within size bytes; returns the end of the
 * destination. */
char *strzcpy(char *destination, const char *source, int size)
{
    char *end;

    strncpy(destination, source, size);
    end = destination + size;
    end[-1] = 0;
    return end;
}

/* Notes the code and the text of an error. */
void gpiSetError(GPIConnection **connection, int errorCode, const char *text)
{
    GPIConnection *client = *connection;

    target_02069ec4(client->errorString, text, GP_ERROR_STRING_LENGTH);
    client->errorCode = errorCode;
}

/* Sets a statistic, which also starts its average again. */
int BucketSet(void *buckets, const char *name, const void *value)
{
    GSBucket *bucket = DoFind(buckets, name);

    if (bucket == 0)
        return 0;
    bucket->sampleCount = 0;
    return DoSet(bucket, value);
}

/* Address of a bucket's value; for a text the text itself. */
int DoGet(GSBucket *bucket)
{
    if (bucket == 0)
        return 0;
    if (bucket->type == bt_string)
        return bucket->value[0];
    return (int)bucket->value;
}

int gti2GetBufferFreeSpace(const GTI2Buffer *buffer)
{
    return buffer->size - buffer->length;
}

void gti2BufferWriteByte(GTI2Buffer *buffer, char value)
{
    buffer->buffer[buffer->length++] = value;
}

/* Object for a connection that this side opens. */
int gti2NewOutgoingConnection(GTI2Socket *socket, GTI2Connection **connection,
                              unsigned int ip, unsigned short port)
{
    int result = gti2NewSocketConnection(socket, connection, ip, port);

    if (result == GT2Success) {
        (*connection)->state = GTI2AwaitingServerChallenge;
        (*connection)->initiated = 1;
        return GT2Success;
    }
    return result;
}

/* Object for a connection that the other side opens. */
int gti2NewIncomingConnection(GTI2Socket *socket, GTI2Connection **connection,
                              unsigned int ip, unsigned short port)
{
    int result = gti2NewSocketConnection(socket, connection, ip, port);

    if (result == GT2Success) {
        (*connection)->state = GTI2AwaitingClientChallenge;
        (*connection)->initiated = 0;
        return GT2Success;
    }
    return result;
}

/* Sends a packet to the other side and notes when. */
int gti2ConnectionSendData(GTI2Connection *connection, const char *data, int length)
{
    if (gti2SocketSend(connection->socket, connection->ip, connection->port, data,
                       length) == 0)
        return 0;
    connection->lastSend = current_time();
    return 1;
}

void gt2CloseSocket(GTI2Socket *socket)
{
    gt2CloseAllConnectionsHard(socket);
    gti2CloseSocket(socket);
}

/* Receives, sends and frees; to be called all the time. */
void gt2Think(GTI2Socket *socket)
{
    if (gti2ReceiveMessages(socket) != 0) {
        if (gti2SocketConnectionsThink(socket) != 0)
            gti2FreeClosedConnections(socket);
    }
}

/* Every state of the handshake counts as GT2Connecting. */
int gt2GetConnectionState(GTI2Connection *connection)
{
    int state = connection->state;

    if (state < GTI2Connected)
        return GT2Connecting;
    if (state == GTI2Connected)
        return GT2Connected;
    if (state == GTI2Closing)
        return GT2Closing;
    return GT2Closed;
}

unsigned int gt2GetRemoteIP(GTI2Connection *connection)
{
    return connection->ip;
}

unsigned short gt2GetRemotePort(GTI2Connection *connection)
{
    return connection->port;
}

unsigned int gt2GetLocalIP(GTI2Socket *socket)
{
    return socket->ip;
}

unsigned short gt2GetLocalPort(GTI2Socket *socket)
{
    return socket->port;
}

int gt2GetOutgoingBufferSize(GTI2Connection *connection)
{
    return connection->outgoingBuffer.size;
}

int gt2GetOutgoingBufferFreeSpace(GTI2Connection *connection)
{
    return connection->outgoingBuffer.size - connection->outgoingBuffer.length;
}

/* The socket below a gt2 socket. */
int gt2GetSocketSOCKET(GTI2Socket *socket)
{
    return socket->socket;
}

/* Sets who gets the packets that are not gt2's. */
void gt2SetUnrecognizedMessageCallback(GTI2Socket *socket, void *callback)
{
    socket->unrecognizedMessageCallback = callback;
}

void gt2SetConnectionData(GTI2Connection *connection, void *data)
{
    connection->userData = data;
}

void *gt2GetConnectionData(GTI2Connection *connection)
{
    return connection->userData;
}

/* Distance of two serial numbers, which wrap around at 16 bits. */
int gti2SNDiff(unsigned int a, unsigned int b)
{
    return (short)(a - b);
}

/* Ends a connection for lack of memory; returns 0 if it was freed meanwhile. */
int gti2ConnectionMemoryError(GTI2Connection *connection)
{
    if (gti2SendClosed(connection) != 0)
        return gti2ConnectionError(connection, GT2OutOfMemory, GT2NotEnoughMemory);
    return 0;
}
