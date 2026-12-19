/* GameSpy ghttp: the SSL handshake of a request. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ghiDoSecuringSession main_0205c2c4_usa_m2c_stackargs_sweep_sp2p4_frame_408
#define ghiAppendDataToBuffer target_02056f1c
#define ghiSendBufferedData target_02057324
#define ghiDecryptReceivedData target_0205756c
#define ghiDoReceive target_020576ac
#define ghiResetBuffer target_02057304
#define ghiCallProgressCallback target_020574bc
/* NAMES END */
#include "wwdiy/gamespy.h"

#define NULL 0

int ghiAppendDataToBuffer(GHIBuffer *buffer, const char *data, int length);
int ghiSendBufferedData(GHIConnection *connection);
int ghiDecryptReceivedData(GHIConnection *connection);
int ghiDoReceive(GHIConnection *connection, char *buffer, int *length);
void ghiResetBuffer(GHIBuffer *buffer);
void ghiCallProgressCallback(GHIConnection *connection, const char *data, int length);

#define RECEIVE_SIZE 0x401

/* GHTTPSecuringSession: starts a session if there is none yet, sends what the
 * handshake produced and feeds it what arrives until the session stands. */
void ghiDoSecuringSession(GHIConnection *connection)
{
    struct {
        int length;
        char data[RECEIVE_SIZE + 3];
    } received;
    int result;

    if (connection->encryptor.initialized == 0 &&
        connection->encryptor.init(connection, &connection->encryptor) ==
            GHIEncryptionResult_Error) {
        connection->completed = 1;
        connection->result = GHTTPEncryptionError;
        return;
    }
    if (connection->sendBuffer.position < connection->sendBuffer.length) {
        if (ghiSendBufferedData(connection) == 0)
            return;
        if (connection->sendBuffer.position < connection->sendBuffer.length)
            return;
        ghiResetBuffer(&connection->sendBuffer);
    }
    received.length = RECEIVE_SIZE;
    result = ghiDoReceive(connection, received.data, &received.length);
    if (result == GHIError || result == GHIConnClosed) {
        connection->completed = 1;
        connection->result = GHTTPEncryptionError;
        return;
    }
    if (result != GHIRecvData)
        return;
    if (ghiAppendDataToBuffer(&connection->decodeBuffer, received.data,
                              received.length) == 0)
        return;
    if (ghiDecryptReceivedData(connection) == 0) {
        connection->completed = 1;
        connection->result = GHTTPEncryptionError;
        return;
    }
    if (connection->encryptor.sessionEstablished == 0)
        return;
    connection->state = GHTTPSendingRequest;
    ghiCallProgressCallback(connection, NULL, 0);
}
