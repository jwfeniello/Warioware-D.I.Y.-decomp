/* GameSpy ghttp: buffers over the caller's memory, and the callbacks. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ghiInitFixedBuffer main_02056e2c_usa_m2c_abi_sweep_sp2p4_natural
#define ghiInitReadOnlyBuffer main_02056e8c_usa_m2c_abi_sweep_sp2p4_natural
#define ghiCallCompletedCallback main_02057464_usa_m2c_abi_sweep_sp2p4_natural
#define ghiCallProgressCallback main_020574bc_usa_m2c_abi_sweep_sp2p4_natural
/* NAMES END */
#include "wwdiy/gamespy.h"

#define NULL 0

/* Sets a buffer up on memory that is given and cannot grow. */
int ghiInitFixedBuffer(GHIConnection *connection, GHIBuffer *buffer, char *data,
                       int size)
{
    if (connection == NULL)
        return 0;
    if (buffer == NULL)
        return 0;
    if (data == NULL)
        return 0;
    if (size <= 0)
        return 0;
    buffer->connection = connection;
    buffer->data = data;
    buffer->size = size;
    buffer->length = 0;
    buffer->position = 0;
    buffer->sizeIncrement = 0;
    buffer->fixed = 1;
    buffer->dontFree = 1;
    buffer->readOnly = 0;
    *buffer->data = 0;
    return 1;
}

/* The same for data that is already there and only read. */
int ghiInitReadOnlyBuffer(GHIConnection *connection, GHIBuffer *buffer, char *data,
                          int size)
{
    if (connection == NULL)
        return 0;
    if (buffer == NULL)
        return 0;
    if (data == NULL)
        return 0;
    if (size <= 0)
        return 0;
    buffer->connection = connection;
    buffer->data = data;
    buffer->size = size;
    buffer->position = 0;
    buffer->sizeIncrement = 0;
    buffer->fixed = 1;
    buffer->dontFree = 1;
    buffer->readOnly = 1;
    buffer->length = size;
    return 1;
}

/* Reports the end of a request, with the file if it was a get. A callback
 * that returns 0 keeps the file's memory for itself. */
void ghiCallCompletedCallback(GHIConnection *connection)
{
    char *data;
    int canFree;

    if (connection->completedCallback == NULL)
        return;
    if (connection->type == GHIGET)
        data = connection->getFileBuffer.data;
    else
        data = NULL;
    canFree = connection->completedCallback(connection->request, connection->result,
                                            data, connection->fileBytesReceived,
                                            connection->callbackParam);
    if (data == NULL)
        return;
    if (canFree == 0)
        connection->getFileBuffer.dontFree = 1;
}

/* Reports the state of a request, with new data of the file if there is. */
void ghiCallProgressCallback(GHIConnection *connection, const char *data, int length)
{
    if (connection->progressCallback == NULL)
        return;
    connection->progressCallback(connection->request, connection->state, data, length,
                                 connection->fileBytesReceived, connection->totalSize,
                                 connection->callbackParam);
}
