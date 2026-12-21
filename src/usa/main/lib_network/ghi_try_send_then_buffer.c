/* GameSpy ghttp: sending with a buffer behind it. */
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
