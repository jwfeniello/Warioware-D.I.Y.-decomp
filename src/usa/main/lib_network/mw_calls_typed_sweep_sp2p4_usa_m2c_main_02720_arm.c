/* GameSpy gt2: the client's answer to the server's challenge. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gti2SendClientResponse main_0206e270_usa_m2c_sweep_sp2p4_byte
#define gti2BufferWriteData target_0206b974
#define gti2BeginReliableMessage target_0206dfc4
#define gti2EndReliableMessage target_0206e0b8
/* NAMES END */
#include "wwdiy/net_stack.h"

int gti2BufferWriteData();
int gti2BeginReliableMessage();
int gti2EndReliableMessage();

/* Sends the 32-byte challenge response and the message the player gives to
 * the host when connecting. Returns 0 when out of memory. */
int gti2SendClientResponse(Gt2Connection *connection, u8 *response, u8 *message, int length) {
    int overflow;

    if (gti2BeginReliableMessage(connection, GTI2_MSG_CLIENT_RESPONSE,
                                 length + (GTI2_HEADER_SIZE + GTI2_RESPONSE_SIZE) + connection->socket->messageOverhead,
                                 &overflow) == 0) {
        return 0;
    }
    if (overflow != 0) {
        return 1;
    }
    gti2BufferWriteData(connection->sendBuffer, response, GTI2_RESPONSE_SIZE);
    gti2BufferWriteData(connection->sendBuffer, message, length);
    if (gti2EndReliableMessage(connection) != 0) {
        return 1;
    }
    return 0;
}
