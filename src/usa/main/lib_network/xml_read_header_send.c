/* GameSpy: growth of the XML writer's text, one XML read function, and
 * sending a HTTP request's buffered data. */
#include "wwdiy/gamespy.h"

int ghiAppendDataToBuffer(GHIBuffer *buffer, const char *data, int length);
char *strncpy(char *destination, const char *source, unsigned int size);
extern char str_header_colon[];
extern char str_header_crlf[];
int gsXmlReadChildAsString(GSXmlReader *reader, const char *tag, const char **text,
                           int *length);
int GOAGetLastError(int socket);
int GSISocketSelect(int socket, int *canRead, int *canWrite, int *hasError);
void *gsirealloc(void *memory, unsigned int size);
int ghiDoSend(GHIConnection *connection, const char *data, int length);

int gsiXmlUtilGrowBuffer(GSXmlWriter *writer)
{
    int capacity = writer->capacity + GS_XML_BUFFER_INCREMENT;
    char *buffer = gsirealloc(writer->buffer, capacity);

    if (buffer == 0)
        return 0;
    if (buffer != writer->buffer)
        writer->buffer = buffer;
    writer->capacity = capacity;
    return 1;
}

/* Copies the text of a child element into a buffer of size bytes, cut off if
 * need be and always terminated. Returns 0 (and "") if there is none. */
int gsXmlReadChildAsStringNT(GSXmlReader *reader, const char *tag, char *buffer,
                             int size)
{
    const char *text = 0;
    int length = 0;

    if (gsXmlReadChildAsString(reader, tag, &text, &length) == 0) {
        buffer[0] = 0;
        return 0;
    }
    strncpy(buffer, text, size < length ? size : length);
    buffer[size - 1 < length ? size - 1 : length] = 0;
    return 1;
}

/* Adds the line "name: value" to a request's headers. */
int ghiAppendHeaderToBuffer(GHIBuffer *buffer, const char *name, const char *value)
{
    if (ghiAppendDataToBuffer(buffer, name, 0) == 0)
        return 0;
    if (ghiAppendDataToBuffer(buffer, str_header_colon, 2) == 0)
        return 0;
    if (ghiAppendDataToBuffer(buffer, value, 0) == 0)
        return 0;
    if (ghiAppendDataToBuffer(buffer, str_header_crlf, 2) != 0)
        return 1;
    return 0;
}

/* Sends what waits in the send buffer as long as the socket takes it. Returns
 * 0 on an error, which ends the request. */
int ghiSendBufferedData(GHIConnection *connection)
{
    int canWrite;
    int hasError;
    int result;

    do {
        result = GSISocketSelect(connection->socket, 0, &canWrite, &hasError);
        if (result == -1 || (result == 1 && hasError != 0)) {
            connection->completed = 1;
            connection->result = GHTTPSocketFailed;
            connection->socketError =
                result != -1 ? 0 : GOAGetLastError(connection->socket);
            return 0;
        }
        if (result < 1 || canWrite == 0)
            return 1;
        result = ghiDoSend(connection,
                           connection->sendBuffer.data + connection->sendBuffer.position,
                           connection->sendBuffer.length - connection->sendBuffer.position);
        if (result == -1)
            return 0;
        connection->sendBuffer.position += result;
    } while (connection->sendBuffer.position < connection->sendBuffer.length);
    return 1;
}
