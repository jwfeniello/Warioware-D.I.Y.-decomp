/* GameSpy ghttp: sending with a buffer behind it. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ghiTrySendThenBuffer main_02057848_usa_m2c_consensus_sweep_sp2p4_byte
#define ghiAppendDataToBuffer target_02056f1c
#define ghiEncryptDataToBuffer target_0205701c
#define ghiSendBufferedData target_02057324
#define ghiDoSend target_020577b4
#define ghiResetBuffer target_02057304
/* NAMES END */
#include "wwdiy/gamespy.h"

int ghiAppendDataToBuffer(GHIBuffer *buffer, const char *data, int length);
int ghiEncryptDataToBuffer(GHIBuffer *buffer, const char *data, unsigned int length);
int ghiSendBufferedData(GHIConnection *connection);
int ghiDoSend(GHIConnection *connection, const char *data, int length);
void ghiResetBuffer(GHIBuffer *buffer);

/* Sends data, encrypted once an https session stands, and buffers what the
 * socket does not take. Returns a GHITrySendResult. */
int ghiTrySendThenBuffer(GHIConnection *connection, const char *data,
                         unsigned int length)
{
    int sent = 0;

    if (connection->encryptor.engine != GHTTPEncryptionEngine_None &&
        connection->encryptor.sessionEstablished == 1) {
        if (ghiEncryptDataToBuffer(&connection->sendBuffer, data, length) == 0)
            return GHITrySendError;
        if (ghiSendBufferedData(connection) == 0)
            return GHITrySendError;
        if (connection->sendBuffer.position < connection->sendBuffer.length)
            return GHITrySendBuffered;
        ghiResetBuffer(&connection->sendBuffer);
        return GHITrySendSent;
    }
    /* What waits already has to go first. */
    if (connection->sendBuffer.position >= connection->sendBuffer.length) {
        sent = ghiDoSend(connection, data, length);
        if (sent == -1)
            return GHITrySendError;
        if (sent == length)
            return GHITrySendSent;
    }
    if (ghiAppendDataToBuffer(&connection->sendBuffer, data + sent, length - sent) == 0)
        return GHITrySendError;
    return GHITrySendBuffered;
}
