/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gti2SetPendingAck main_0206d498_usa_call
#define gti2Listen main_0206eb80_usa
#define gti2SocketError main_0206f14c_usa_call
#define OutputMapping main_0206f47c_usa_call
#define qr2_register_natneg_callback main_02070f44_usa_call
#define qr2_register_clientmessage_callback main_02070f5c_usa_call
#define qr2_register_publicaddress_callback main_02070f74_usa_call
#define qr2_think main_02070f8c_usa_call
#define qr2_keybuffer_add main_02071268_usa_body
#define encode_ct main_02071474_usa_body
#define qr_add_packet_header main_020716c4_usa_body
#define qr_build_query_reply main_02071aa8_usa_call
#define gCurrentQr2 target_020c5bac
#define qr_build_partial_query_reply target_02071844
#define current_time target_02050664
#define gti2SocketErrorCallback target_0206ba14
#define gt2CloseAllConnectionsHard target_0206c938
#define gti2CloseSocket target_0206eb3c
#define qr2_check_queries target_02070fc8
#define qr2_check_send_heartbeat target_02071074
#define qr2_expire_ip_verify target_020722a8
/* NAMES END */
/* GameSpy: the rest of gt2's small functions, an empty one of natneg, and
 * qr2, which announces a game server and answers queries about it. */
#include "wwdiy/gamespy.h"

#define QR2_MAX_DATA_SIZE 1400
#define QR2_MAX_KEYS 254

/* A packet that is being written. */
typedef struct QR2Buffer {
    char data[QR2_MAX_DATA_SIZE];
    int length;                          /* 0x578 */
} QR2Buffer;
GAMESPY_FIELD(QR2Buffer, length, 0x578);

/* Comes with a query and goes back in the answer. */
typedef struct QR2RequestKey {
    unsigned char bytes[4];
} QR2RequestKey;

/* Numbers of the values a game has. */
typedef struct QR2KeyBuffer {
    unsigned char keys[QR2_MAX_KEYS + 2];
    int count;                           /* 0x100 */
} QR2KeyBuffer;
GAMESPY_FIELD(QR2KeyBuffer, count, 0x100);

typedef struct QR2 {
    unsigned char unused0[0xA0];
    void *natnegCallback;                /* 0xA0 */
    void *clientMessageCallback;         /* 0xA4 */
    void *publicAddressCallback;         /* 0xA8 */
    unsigned char unusedAC[0xBC - 0xAC];
    int isPublic;                        /* 0xBC listed by the master server */
} QR2;
GAMESPY_FIELD(QR2, isPublic, 0xBC);

/* Kinds of values a query asks for. */
enum { key_server, key_player, key_team };

extern QR2 *gCurrentQr2;

extern unsigned int current_time(void);
extern int gti2SocketErrorCallback(GTI2Socket *socket);
extern void gt2CloseAllConnectionsHard(GTI2Socket *socket);
extern void gti2CloseSocket(GTI2Socket *socket);
extern void qr2_check_queries(QR2 *qr2);
extern void qr2_check_send_heartbeat(QR2 *qr2);
extern void qr_build_partial_query_reply(QR2 *qr2, QR2Buffer *buffer, int keyType,
                                         int keyCount, unsigned char *keys);
extern void qr2_expire_ip_verify(QR2 *qr2);

/* Notes that a received message has to be acknowledged. */
void gti2SetPendingAck(GTI2Connection *connection)
{
    if (connection->pendingAck == 0) {
        connection->pendingAck = 1;
        connection->pendingAckTime = current_time();
    }
}

void gti2Listen(GTI2Socket *socket, void *callback)
{
    socket->connectAttemptCallback = callback;
}

/* Closes a socket that failed, after telling the app once. */
void gti2SocketError(GTI2Socket *socket)
{
    if (socket->error == 0) {
        socket->error = 1;
        gt2CloseAllConnectionsHard(socket);
        if (gti2SocketErrorCallback(socket) != 0)
            gti2CloseSocket(socket);
    }
}

/* Empty; the NAT type detection calls it for each address it found. */
void OutputMapping(void)
{
}

/* The callbacks of a server; NULL means the one that was started last. */
void qr2_register_natneg_callback(QR2 *qr2, void *callback)
{
    if (qr2 == 0)
        qr2 = gCurrentQr2;
    qr2->natnegCallback = callback;
}

void qr2_register_clientmessage_callback(QR2 *qr2, void *callback)
{
    if (qr2 == 0)
        qr2 = gCurrentQr2;
    qr2->clientMessageCallback = callback;
}

void qr2_register_publicaddress_callback(QR2 *qr2, void *callback)
{
    if (qr2 == 0)
        qr2 = gCurrentQr2;
    qr2->publicAddressCallback = callback;
}

/* Tells the master server that the game is still there and answers queries;
 * to be called all the time. */
void qr2_think(QR2 *qr2)
{
    if (qr2 == 0)
        qr2 = gCurrentQr2;
    if (qr2->isPublic != 0)
        qr2_check_send_heartbeat(qr2);
    qr2_check_queries(qr2);
    qr2_expire_ip_verify(qr2);
}

/* Adds a value's number; 0 if there is no room or the number is invalid. */
int qr2_keybuffer_add(QR2KeyBuffer *buffer, int key)
{
    if (buffer->count >= QR2_MAX_KEYS)
        return 0;
    if (key < 1 || key > QR2_MAX_KEYS)
        return 0;
    buffer->keys[buffer->count++] = key;
    return 1;
}

/* Base 64 character of 6 bits. */
int encode_ct(unsigned int value)
{
    if (value < 26)
        return (unsigned char)(value + 'A');
    if (value < 52)
        return (unsigned char)(value - 26 + 'a');
    if (value < 62)
        return (unsigned char)(value - 52 + '0');
    if (value == 62)
        return '+';
    if (value == 63)
        return '/';
    return 0;
}

/* Starts a packet with its type and the 4 byte key of the query. */
void qr_add_packet_header(QR2Buffer *buffer, char type, const QR2RequestKey *requestKey)
{
    buffer->data[0] = type;
    *(QR2RequestKey *)&buffer->data[1] = *requestKey;
    buffer->length = 1 + sizeof(QR2RequestKey);
}

/* Writes the values that a query asks for: of the server, the players and the
 * teams. */
void qr_build_query_reply(QR2 *qr2, QR2Buffer *buffer, int serverKeyCount,
                          unsigned char *serverKeys, int playerKeyCount,
                          unsigned char *playerKeys, int teamKeyCount,
                          unsigned char *teamKeys)
{
    qr_build_partial_query_reply(qr2, buffer, key_server, serverKeyCount, serverKeys);
    qr_build_partial_query_reply(qr2, buffer, key_player, playerKeyCount, playerKeys);
    qr_build_partial_query_reply(qr2, buffer, key_team, teamKeyCount, teamKeys);
}
