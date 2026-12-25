/* GameSpy ghttp: receiving the file. */
#include "wwdiy/gamespy.h"

#define NULL 0

void gsifree(void *memory);
int ghiProcessIncomingFileData(GHIConnection *connection, char *data, int length);
int current_time(void);
int ghiAppendDataToBuffer(GHIBuffer *buffer, const char *data, int length);
int ghiDecryptReceivedData(GHIConnection *connection);
int ghiDoReceive(GHIConnection *connection, char *buffer, int *length);
char *gsimalloc(unsigned int size);

#define RECEIVE_SIZE 0x2000

/* GHTTPReceivingFile: handles what arrives for up to maxRecvTime ms. The
 * request is complete when the server closes the connection; before the
 * announced size is reached the file is incomplete. */
void ghiDoReceivingFile(GHIConnection *connection)
{
    char *buffer;
    int length;
    int decodedLength;
    GHIRecvResult result;
    unsigned int startTime = current_time();
    unsigned int elapsed = 0;

    buffer = gsimalloc(RECEIVE_SIZE);
    if (buffer == NULL) {
        connection->completed = GHTTPTrue;
        connection->result = GHTTPOutOfMemory;
        return;
    }
    while (!connection->completed && elapsed < connection->maxRecvTime) {
        length = RECEIVE_SIZE;
        result = ghiDoReceive(connection, buffer, &length);
        if (result == GHIError || result == GHINoData)
            break;
        if (result == GHIConnClosed) {
            connection->completed = GHTTPTrue;
            if (connection->totalSize > 0 &&
                connection->fileBytesReceived < connection->totalSize)
                connection->result = GHTTPFileIncomplete;
            break;
        }
        if (connection->encryptor.engine != GHTTPEncryptionEngine_None) {
            if (!ghiAppendDataToBuffer(&connection->decodeBuffer, buffer, length))
                break;
            connection->recvBuffer.length = connection->recvBuffer.position;
            if (!ghiDecryptReceivedData(connection)) {
                connection->completed = GHTTPTrue;
                connection->result = GHTTPEncryptionError;
                break;
            }
            decodedLength = connection->recvBuffer.length - connection->recvBuffer.position;
            if (decodedLength != 0) {
                if (ghiProcessIncomingFileData(
                        connection,
                        connection->recvBuffer.data + connection->recvBuffer.position,
                        decodedLength)) {
                    /* on to the next part */
                } else {
                    break;
                }
            }
        } else if (!ghiProcessIncomingFileData(connection, buffer, length)) {
            break;
        }
        elapsed = current_time() - startTime;
    }
    gsifree(buffer);
}
