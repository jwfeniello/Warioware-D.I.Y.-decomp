/* GameSpy qr2: packets that arrive at a hosted game. */
#include "wwdiy/net_stack.h"

typedef void (*CdKeyProcess)(char *packet, int length, int sender);
typedef void (*AddErrorCallback)(int error, char *message, void *userData);

extern Qr2Record *gCurrentQr2;
extern char str_02x[];
void qr_add_packet_header(Qr2Buffer *buffer, int type, char *key);
int qr2_process_ip_verify(Qr2Record *record, Qr2Buffer *answer, int sender);
int qr2_check_ip_verify(Qr2Record *record, int sender, u32 challenge);
void qr_process_query(Qr2Record *record, Qr2Buffer *answer, char *data, int length, int sender);
int STD_TSScanf(const char *text, const char *format, ...);
void handle_public_address(Qr2Record *record, char *text);
void compute_challenge_response(Qr2Record *record, Qr2Buffer *answer, char *data, int length);
void *memcpy(void *destination, const void *source, unsigned long size);
int qr_got_recent_message(Qr2Record *record, int messageId);
void qr_process_client_message(Qr2Record *record, char *message, int length);
int nonport_sendto(int sock, const char *data, int length, int flags, int to, int toLength);

/* Packets begin with two magic bytes, the type and the 4-byte instance key. */
#define QR2_MAGIC_1 0xfe
#define QR2_MAGIC_2 0xfd
#define QR2_KEY_LENGTH 4
#define QR2_HEADER_SIZE 7

enum {
    QR2_PACKET_QUERY = 0,
    QR2_PACKET_CHALLENGE = 1,
    QR2_PACKET_ECHO = 2,
    QR2_PACKET_ADD_ERROR = 4,
    QR2_PACKET_ECHO_RESPONSE = 5,
    QR2_PACKET_CLIENT_MESSAGE = 6,
    QR2_PACKET_CLIENT_MESSAGE_ACK = 7,
    QR2_PACKET_PREQUERY_IP_VERIFY = 9
};
#define QR2_OPTION_USE_QUERY_CHALLENGE 0x80
#define QR2_ECHO_LENGTH 32

#define NTOHL(x) ((((x) >> 24) & 0xff) | (((x) >> 8) & 0xff00) | \
                  (((x) << 8) & 0xff0000) | (((x) << 24) & 0xff000000))

/* Handles one packet and sends the answer: queries of players get the state
 * of the game; the rest comes from the master server, which alone knows the
 * key of this game. `sender` is the address it came from. */
void qr2_parse_queryA(Qr2Record *record, char *packet, int length, int sender)
{
    Qr2Buffer answer;
    char *key;
    char *data;
    char type;
    int i; /* also takes the id of a client message */

    answer.length = 0;
    if (record == NULL)
        record = gCurrentQr2;
    if (packet[0] == ';') {
        if (record->cdkeyProcess != NULL)
            ((CdKeyProcess)record->cdkeyProcess)(packet, length, sender);
        return;
    }
    if (length < QR2_HEADER_SIZE)
        return;
    if ((u8)packet[0] != QR2_MAGIC_1 || (u8)packet[1] != QR2_MAGIC_2)
        return;
    if (record->listedState > 0)
        record->listedState = 0;
    type = packet[2];
    key = &packet[3];
    data = packet + QR2_HEADER_SIZE;
    length -= QR2_HEADER_SIZE;
    qr_add_packet_header(&answer, type, key);

    switch (type) {
    case QR2_PACKET_PREQUERY_IP_VERIFY:
        if (!qr2_process_ip_verify(record, &answer, sender))
            return;
        break;

    case QR2_PACKET_QUERY:
        if ((record->backendOptions & QR2_OPTION_USE_QUERY_CHALLENGE) ==
            QR2_OPTION_USE_QUERY_CHALLENGE) {
            u32 challenge;

            if (length < 4)
                return;
            challenge = *(u32 *)data;
            data += 4;
            length -= 4;
            challenge = NTOHL(challenge);
            if (!qr2_check_ip_verify(record, sender, challenge))
                return;
        }
        qr_process_query(record, &answer, data, length, sender);
        return;

    case QR2_PACKET_CHALLENGE:
        for (i = 0; i < QR2_KEY_LENGTH; i++) {
            if (key[i] != (char)record->instanceKey[i])
                return;
        }
        /* The end of the text holds the options and our public address in hex. */
        if (length >= 15) {
            char *end = data + length;
            int options;

            STD_TSScanf(end - 15, str_02x, &options);
            record->backendOptions = options;
            if (record->publicAddressCallback != NULL)
                handle_public_address(record, end - 13);
        }
        compute_challenge_response(record, &answer, data, length);
        break;

    case QR2_PACKET_ECHO:
        if (length > QR2_ECHO_LENGTH)
            length = QR2_ECHO_LENGTH;
        answer.data[0] = QR2_PACKET_ECHO_RESPONSE;
        memcpy(answer.data + answer.length, data, length);
        answer.length += length;
        break;

    case QR2_PACKET_ADD_ERROR:
        if (record->listedState == -1)
            return;
        for (i = 0; i < QR2_KEY_LENGTH; i++) {
            if (key[i] != (char)record->instanceKey[i])
                return;
        }
        if (length < 2)
            return;
        record->listedState = -1;
        ((AddErrorCallback)record->addErrorCallback)(data[0], data + 1, record->userData);
        return;

    case QR2_PACKET_CLIENT_MESSAGE:
        for (i = 0; i < QR2_KEY_LENGTH; i++) {
            if (key[i] != (char)record->instanceKey[i])
                return;
        }
        if (length < 4)
            return;
        /* Acknowledged each time, but only handed on once. */
        answer.data[0] = QR2_PACKET_CLIENT_MESSAGE_ACK;
        __memcpy(answer.data + answer.length, data, 4);
        answer.length += 4;
        __memcpy(&i, data, 4);
        if (!qr_got_recent_message(record, i))
            qr_process_client_message(record, data + 4, length - 4);
        break;

    default:
        return;
    }
    nonport_sendto(record->heartbeatSocket, (char *)answer.data, answer.length, 0, sender, 8);
}
