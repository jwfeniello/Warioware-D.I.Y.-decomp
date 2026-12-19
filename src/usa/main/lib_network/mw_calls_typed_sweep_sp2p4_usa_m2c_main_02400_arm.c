/* GameSpy ghttp: the size line of a chunked answer. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ghiParseChunkSize main_0205cbfc_usa_m2c_sweep_sp2p4_byte
#define ghiAppendToChunkHeaderBuffer main_0205cc24_usa_m2c_sweep_sp2p4_byte
#define memcpy target_020a8c44
#define str_hexadecimal_020c47d4 target_020c47d4
#define STD_TSScanf target_020a67b8
/* NAMES END */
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
