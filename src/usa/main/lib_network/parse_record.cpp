/* SSL: receiving a record. */
#include "wwdiy/net_stack.h"

typedef u8 *(*AllocFunction)(u32);
typedef void (*FreeFunction)(u8 *);
extern "C" AllocFunction gCpsAlloc;
extern "C" FreeFunction gCpsFree;
extern "C" u8 *CPSi_TcpReadRaw(u32 *, CpsSocket *);
extern "C" void CPSi_SocConsumeRaw(int, CpsSocket *);
extern "C" int tcp_read_raw_nbytes(u8 *, u32, CpsSocket *);
extern "C" void client_hello_v2(SslConnection *, u8 *);
extern "C" void update_digest(SslConnection *, u8 *, u32);
extern "C" void parse_record_in_buf(SslConnection *, u8 *);

/* First byte of a hello in the format of SSL 2. */
#define SSL2_HEADER 0x80

/* Waits for the next record, reads all of it and acts on it. Returns the new
 * state of the connection. A server also accepts an SSL 2 hello at first. */
#pragma optimize_for_size off
extern "C" u32 parse_record(CpsSocket *socket)
{
    SslConnection *connection = socket->ssl;
    u32 length;
    u8 *header;
    u8 *record;

    do {
        header = CPSi_TcpReadRaw(&length, socket);
        if (length == 0) {
            connection->state = SSL_STATE_ERROR;
            return SSL_STATE_ERROR;
        }
    } while (length < SSL_HEADER_SIZE);
    if (header[0] == SSL2_HEADER) {
        if (connection->isServer != 0 && connection->state == SSL_STATE_START) {
            length = header[1];
            CPSi_SocConsumeRaw(2, socket);
            record = gCpsAlloc(length);
            if (record == 0) {
                connection->state = SSL_STATE_ERROR;
                return SSL_STATE_ERROR;
            }
            if (tcp_read_raw_nbytes(record, length, socket) != 0 || record[0] != SSL_MSG_CLIENT_HELLO)
                connection->state = SSL_STATE_ERROR;
            else
                client_hello_v2(connection, record + 1);
            update_digest(connection, record, length);
            gCpsFree(record);
        } else {
            connection->state = SSL_STATE_ERROR;
        }
    } else {
        length = (header[3] << 8) + header[4] + SSL_HEADER_SIZE;
        if (length > SSL_MAX_RECORD) {
            connection->state = SSL_STATE_ERROR;
            return SSL_STATE_ERROR;
        }
        record = gCpsAlloc(length);
        if (record == 0) {
            connection->state = SSL_STATE_ERROR;
            return SSL_STATE_ERROR;
        }
        if (tcp_read_raw_nbytes(record, length, socket) != 0) {
            gCpsFree(record);
            connection->state = SSL_STATE_ERROR;
            return SSL_STATE_ERROR;
        }
        parse_record_in_buf(connection, record);
    }
    return connection->state;
}
