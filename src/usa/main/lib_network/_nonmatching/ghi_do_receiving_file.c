/* GameSpy ghttp: receiving the file. Draft: the build uses the retail code. */
#include "wwdiy/gamespy.h"

#define NULL 0

void gsifree(void *memory);
extern int ghiProcessIncomingFileData(GHIConnection *connection, char *data, int length);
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
    int startTime;
    unsigned int elapsed;
    int position;
    int decodedLength;
    int totalSize;
    int result;
    int length;

    startTime = current_time();
    elapsed = 0;
    buffer = gsimalloc(RECEIVE_SIZE);
    if (buffer == NULL) {
        connection->completed = 1;
        connection->result = GHTTPOutOfMemory;
        return;
    }
again:
    if (connection->completed == 0 && elapsed < connection->maxRecvTime) {
        length = RECEIVE_SIZE;
        result = ghiDoReceive(connection, buffer, &length);
        switch (result) {
        case GHIError:
        case GHIConnClosed:
            connection->completed = 1;
            totalSize = connection->totalSize;
            if (totalSize > 0) {
                if (connection->fileBytesReceived < totalSize)
                    connection->result = GHTTPFileIncomplete;
            }
            break;
        case GHINoData:
            break;
        default:
            if (connection->encryptor.engine != GHTTPEncryptionEngine_None) {
                if (ghiAppendDataToBuffer(&connection->decodeBuffer, buffer, length) != 0) {
                    connection->recvBuffer.length = connection->recvBuffer.position;
                    if (ghiDecryptReceivedData(connection) == 0) {
                        connection->completed = 1;
                        connection->result = GHTTPEncryptionError;
                    } else {
                        position = connection->recvBuffer.position;
                        decodedLength = connection->recvBuffer.length - position;
                        if (decodedLength != 0) {
                            if (ghiProcessIncomingFileData(
                                    connection, connection->recvBuffer.data + position,
                                    decodedLength) != 0)
                                goto received;
                        } else {
                            goto received;
                        }
                    }
                }
            } else if (ghiProcessIncomingFileData(connection, buffer, length) != 0) {
received:
                elapsed = current_time() - startTime;
                goto again;
            }
            break;
        }
    }
    gsifree(buffer);
}
