/* SSL: what to do with a record that was received. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define parse_record_in_buf main_02081a58_usa_ProcessRecord
#define gCpsFree target_021cdb84
#define make_plaintext target_0208158c
#define MI_CpuFill8 target_0209561c
#define client_hello target_02080cf8
#define rcv_client_key_exchange target_0208129c
#define rcv_server_hello target_02080ac0
#define rcv_certificate target_0208089c
#define rcv_finished target_02081490
#define update_digest target_02081a2c
/* NAMES END */
#include "wwdiy/net_stack.h"

typedef void (*FreeFunction)(u8 *);
extern "C" FreeFunction gCpsFree;
extern "C" u32 make_plaintext(SslConnection *, u8 *);
extern "C" void MI_CpuFill8(void *, int, int);
extern "C" void client_hello(SslConnection *, u8 *);
extern "C" void rcv_client_key_exchange(SslConnection *, u8 *);
extern "C" void rcv_server_hello(SslConnection *, u8 *);
extern "C" void rcv_certificate(SslConnection *, u8 *);
extern "C" void rcv_finished(SslConnection *, u8 *);
extern "C" void update_digest(SslConnection *, u8 *, u32);

#define SSL_ALERT_LEVEL_FATAL 2

/* Deciphers the record if need be and acts on it: the handshake messages move
 * the connection's state on; application data stays in the connection until
 * it is read; everything else frees the record. Draft: not retail's code. */
extern "C" void parse_record_in_buf(SslConnection *connection, u8 *record)
{
    u32 state = connection->state;
    u32 length;
    u32 type;
    u8 *data;

    if (state == SSL_STATE_ERROR) {
        gCpsFree(record);
        return;
    }
    length = (record[3] << 8) + record[4] + SSL_HEADER_SIZE;
    type = record[0];
    if (((u8)(state - SSL_STATE_CHANGE_CIPHER_SPEC) <= 1 && type != SSL_RECORD_ALERT) ||
        (type == SSL_RECORD_ALERT && length > SSL_HEADER_SIZE + 2)) {
        length = make_plaintext(connection, record);
        state = connection->state;
        if (state == SSL_STATE_ERROR) {
            gCpsFree(record);
            return;
        }
    }
    data = record + SSL_HEADER_SIZE;
    length -= SSL_HEADER_SIZE;
    switch (type) {
    case SSL_RECORD_CHANGE_CIPHER_SPEC:
        if (connection->receiveMac == 0) {
            connection->state = SSL_STATE_ERROR;
        } else {
            MI_CpuFill8(connection->receiveSequence, 0, 8);
            connection->state = SSL_STATE_CHANGE_CIPHER_SPEC;
        }
        break;
    case SSL_RECORD_ALERT:
        if (data[0] == SSL_ALERT_LEVEL_FATAL)
            connection->state = SSL_STATE_ERROR;
        break;
    case SSL_RECORD_HANDSHAKE:
        for (;;) {
            u32 message = data[0];
            u32 messageLength = (data[1] << 16) + (data[2] << 8) + data[3];
            data += 4;
            switch (message) {
            case SSL_MSG_CLIENT_HELLO:
                if (connection->isServer != 0 && state == SSL_STATE_START)
                    client_hello(connection, data);
                break;
            case SSL_MSG_SERVER_HELLO:
                rcv_server_hello(connection, data);
                break;
            case SSL_MSG_CERTIFICATE:
                rcv_certificate(connection, data);
                connection->certificateRequested = 0;
                break;
            case SSL_MSG_CERTIFICATE_REQUEST:
                connection->certificateRequested = 1;
                break;
            case SSL_MSG_SERVER_HELLO_DONE:
                connection->state = SSL_STATE_SERVER_HELLO_DONE;
                break;
            case SSL_MSG_CLIENT_KEY_EXCHANGE:
                rcv_client_key_exchange(connection, data);
                break;
            case SSL_MSG_FINISHED:
                rcv_finished(connection, data);
                break;
            default:
                connection->state = SSL_STATE_ERROR;
                break;
            }
            update_digest(connection, data - 4, messageLength + 4);
            data += messageLength;
            length -= messageLength + 4;
            if (length == 0)
                break;
            state = connection->state;
            if (state == SSL_STATE_ERROR)
                break;
        }
        break;
    case SSL_RECORD_APPLICATION_DATA:
        connection->record = record;
        connection->recordPosition = SSL_HEADER_SIZE;
        connection->recordEnd = length + SSL_HEADER_SIZE;
        connection->recordReady = 1;
        return;
    default:
        connection->state = SSL_STATE_ERROR;
        break;
    }
    gCpsFree(record);
}
