/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gti2ConnectionCommunicationError main_0206cad4_usa_typed
#define gti2SendAppReliable main_0206e100_usa_typed
#define gti2SendClientChallenge main_0206e174_usa_typed
#define gti2SendServerChallenge main_0206e1dc_usa_typed
#define gti2SendReject main_0206e358_usa_typed
#define gti2BufferWriteData target_0206b974
#define gti2BeginReliableMessage target_0206dfc4
#define gti2EndReliableMessage target_0206e0b8
#define gti2ConnectionError target_0206ca40
/* NAMES END */
/* GameSpy gt2: the reliable messages. Each reports 1 if it was sent or only
 * failed for a full buffer, which ends the connection in an orderly way, and
 * 0 if the connection is gone. */
#include "wwdiy/gamespy.h"

extern int gti2ConnectionError(GTI2Connection *connection, int result, int reason);
extern int gti2BeginReliableMessage(GTI2Connection *connection, int type, int length,
                                    int *isOverflow);
extern int gti2EndReliableMessage(GTI2Connection *connection);
extern void gti2BufferWriteData(GTI2Buffer *buffer, const char *data, int length);

/* Ends a connection whose other side does not follow the protocol. */
int gti2ConnectionCommunicationError(GTI2Connection *connection)
{
    return gti2ConnectionError(connection, GT2NegotiationError, GT2CommunicationError);
}

/* A message of the app. */
int gti2SendAppReliable(GTI2Connection *connection, const char *message, int length)
{
    int isOverflow;

    if (gti2BeginReliableMessage(connection, GTI2MsgAppReliable,
                                 length + GTI2_RELIABLE_HEADER_LENGTH, &isOverflow) == 0)
        return 0;
    if (isOverflow != 0)
        return 1;
    gti2BufferWriteData(&connection->outgoingBuffer, message, length);
    return gti2EndReliableMessage(connection) != 0;
}

/* First step of the handshake, by the side that connects. */
int gti2SendClientChallenge(GTI2Connection *connection, const char *challenge)
{
    int isOverflow;

    if (gti2BeginReliableMessage(connection, GTI2MsgClientChallenge,
                                 connection->socket->protocolOffset +
                                     GTI2_RELIABLE_HEADER_LENGTH + GTI2_CHALLENGE_LENGTH,
                                 &isOverflow) == 0)
        return 0;
    if (isOverflow != 0)
        return 1;
    gti2BufferWriteData(&connection->outgoingBuffer, challenge, GTI2_CHALLENGE_LENGTH);
    return gti2EndReliableMessage(connection) != 0;
}

/* Second step: the answer to the client's challenge and one of our own. */
int gti2SendServerChallenge(GTI2Connection *connection, const char *response,
                            const char *challenge)
{
    int isOverflow;

    if (gti2BeginReliableMessage(connection, GTI2MsgServerChallenge,
                                 connection->socket->protocolOffset +
                                     GTI2_RELIABLE_HEADER_LENGTH + GTI2_RESPONSE_LENGTH +
                                     GTI2_CHALLENGE_LENGTH,
                                 &isOverflow) == 0)
        return 0;
    if (isOverflow != 0)
        return 1;
    gti2BufferWriteData(&connection->outgoingBuffer, response, GTI2_RESPONSE_LENGTH);
    gti2BufferWriteData(&connection->outgoingBuffer, challenge, GTI2_CHALLENGE_LENGTH);
    if (gti2EndReliableMessage(connection) == 0)
        return 0;
    connection->challengeTime = connection->lastSend;
    return 1;
}

/* Refuses a connection, with a message of the app. */
int gti2SendReject(GTI2Connection *connection, const char *message, int length)
{
    int isOverflow;

    if (gti2BeginReliableMessage(connection, GTI2MsgReject,
                                 length + GTI2_RELIABLE_HEADER_LENGTH +
                                     connection->socket->protocolOffset,
                                 &isOverflow) == 0)
        return 0;
    if (isOverflow != 0)
        return 1;
    gti2BufferWriteData(&connection->outgoingBuffer, message, length);
    return gti2EndReliableMessage(connection) != 0;
}
