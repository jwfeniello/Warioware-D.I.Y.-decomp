/* GameSpy ghttp: the size line of a chunked answer. */
#include "wwdiy/gamespy.h"

void memcpy(void *destination, const void *source, unsigned int size);
extern char str_hexadecimal_020c47d4[];
int STD_TSScanf(const char *text, const char *format, ...);

/* Size of the next chunk, -1 if the line does not hold one. */
int ghiParseChunkSize(GHIConnection *connection)
{
    int size;

    if (STD_TSScanf(connection->chunkHeader, str_hexadecimal_020c47d4, &size) != 1)
        return -1;
    return size;
}

/* Collects the start of the size line; more than ten characters are not
 * needed. */
void ghiAppendToChunkHeaderBuffer(GHIConnection *connection, const char *data, int length)
{
    if (length == 0)
        return;
    if (connection->chunkHeaderLength < GHI_CHUNK_HEADER_LENGTH) {
        int count = GHI_CHUNK_HEADER_LENGTH - connection->chunkHeaderLength;

        if (count >= length)
            count = length;
        memcpy(connection->chunkHeader + connection->chunkHeaderLength, data, count);
        connection->chunkHeaderLength += count;
        connection->chunkHeader[connection->chunkHeaderLength] = 0;
    }
}
