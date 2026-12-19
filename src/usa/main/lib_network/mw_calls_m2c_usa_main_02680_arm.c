/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gti2HandleAppUnreliable main_0206cc10_usa_m2c
#define gti2HandleAccept main_0206cfd0_usa_m2c
#define gti2IncomingBufferMessageCompare main_0206d1cc_usa_m2c
#define gti2HandleAck main_0206d670_usa_m2c
#define gti2HandlePing main_0206d798_usa_m2c
#define gti2ConnectionCommunicationError target_0206cad4
#define gti2SNDiff target_0206ca30
#define gti2SendPong target_0206e704
#define gti2UShortFromBuffer target_0206c9fc
#define gti2HandleESN target_0206cb14
#define ArrayLength target_0204f800
#define gti2ConnectedCallback target_0206bb64
#define gti2ReceivedCallback target_0206bc0c
#define gti2ReceiveFilterCallback target_0206be98
/* NAMES END */
/* GameSpy gt2: handling of received messages. The functions return 0 if the
 * connection was freed meanwhile. */
#include "wwdiy/gamespy.h"

int gti2SNDiff(unsigned short a, unsigned short b);
int gti2SendPong(GTI2Connection *connection, const char *message, int length);
extern unsigned short gti2UShortFromBuffer(const char *buffer, int position);
extern int gti2ConnectionCommunicationError(GTI2Connection *connection);
extern int gti2HandleESN(GTI2Connection *connection, unsigned short expectedSerialNumber);
int ArrayLength(GSArray *array);
int gti2ConnectedCallback(GTI2Connection *connection, int result, const char *message,
                          int length);
int gti2ReceivedCallback(GTI2Connection *connection, const char *message, int length,
                         int isReliable);
int gti2ReceiveFilterCallback(GTI2Connection *connection, int filterIndex,
                              const char *message, int length, int isReliable);

/* Hands an unreliable message to the first receive filter, or to the app if
 * there are none. */
int gti2HandleAppUnreliable(GTI2Connection *connection, const char *message, int length)
{
    if (connection->state != GTI2Connected && connection->state != GTI2Closing)
        return 1;
    if (ArrayLength(connection->receiveFilters) != 0)
        return gti2ReceiveFilterCallback(connection, 0, message, length, 0) != 0 ? 1 : 0;
    if (gti2ReceivedCallback(connection, message, length, 0) != 0)
        return 1;
    return 0;
}

/* The other side accepted: the connection stands. */
int gti2HandleAccept(GTI2Connection *connection)
{
    if (connection->state != GTI2AwaitingAcceptance)
        return gti2ConnectionCommunicationError(connection) != 0 ? 1 : 0;
    connection->state = GTI2Connected;
    if (gti2ConnectedCallback(connection, GT2Success, 0, 0) != 0)
        return 1;
    return 0;
}

/* Sorts the messages that arrived too early by their serial numbers. */
int gti2IncomingBufferMessageCompare(const GTI2IncomingMessage *a,
                                     const GTI2IncomingMessage *b)
{
    return gti2SNDiff(a->serialNumber, b->serialNumber);
}

/* An acknowledgement: only the number of the message expected next. */
int gti2HandleAck(GTI2Connection *connection, const char *message, int length)
{
    if (length != 2)
        return gti2ConnectionCommunicationError(connection) != 0 ? 1 : 0;
    if (gti2HandleESN(connection, gti2UShortFromBuffer(message, 0)) != 0)
        return 1;
    return 0;
}

/* Sends a ping back as a pong. */
int gti2HandlePing(GTI2Connection *connection, const char *message, int length)
{
    return gti2SendPong(connection, message, length);
}
