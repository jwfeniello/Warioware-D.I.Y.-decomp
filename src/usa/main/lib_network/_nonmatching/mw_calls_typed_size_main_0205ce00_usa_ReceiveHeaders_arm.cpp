/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ghiDoReceivingHeaders main_0205ce00_usa_ReceiveHeaders
#define strstr target_020ab7b4
#define strncmp target_020ab684
#define strlen target_020ab40c
#define gsimalloc target_020511fc
#define ghiAppendDataToBuffer target_02056f1c
#define ghiCallProgressCallback target_020574bc
#define str_lf_lf target_020c47d8
#define gsifree target_0205122c
#define ghiDoReceive target_020576ac
#define ghiDecryptReceivedData target_0205756c
#define memmove target_020a8c64
#define ghiResetBuffer target_02057304
#define OS_SPrintf target_02092cbc
#define nonport_goastrdup target_020505e4
#define atoi target_020ad0a4
#define GOAGetLastError target_020501f4
#define ghiProcessIncomingFileData target_0205cc78
#define str_crlf_020c4760 target_020c4760
#define str_crlf_crlf target_020c47dc
#define str_Location target_020c47e4
#define str_http_s_d_s target_020c47f0
#define str_Content_Length_020c4800 target_020c4800
#define str_Transfer_Encoding_chunked target_020c4810
#define str_2147483647 target_020ba5fc
/* NAMES END */
/* GameSpy ghttp: the header lines of an answer. Draft: the build uses the
 * retail code. */
#include "wwdiy/gamespy.h"

extern "C" {
char *gsimalloc(int size);
void gsifree(void *memory);
int ghiDoReceive(GHIConnection *connection, char *buffer, int *length);
int ghiAppendDataToBuffer(GHIBuffer *buffer, char *data, int length);
int ghiDecryptReceivedData(GHIConnection *connection);
int strncmp(const char *a, const char *b, int size);
/* The register checker takes a leftover r2 for an argument of strstr (a
 * conditional load reads it), so it is passed here as a third one. */
char *strstr(const char *text, const char *part, int leftover);
void memmove(void *destination, const void *source, int size);
void ghiResetBuffer(GHIBuffer *buffer);
void ghiCallProgressCallback(GHIConnection *connection, int data, int length);
int strlen(const char *text);
void OS_SPrintf(char *destination, const char *format, int server, int port, char *path);
char *nonport_goastrdup(const char *text);
int atoi(const char *text);
int GOAGetLastError(int socket);
void ghiProcessIncomingFileData(GHIConnection *connection, char *data, int length);
extern const char str_crlf_020c4760[];
extern const char str_lf_lf[];
extern const char str_crlf_crlf[];
extern const char str_Location[];
extern const char str_http_s_d_s[];
extern const char str_Content_Length_020c4800[];
extern const char str_Transfer_Encoding_chunked[];
extern const char str_2147483647[];
extern const unsigned short target_020bf8e8[]; /* character classes of ctype.h */
}

#define RECEIVE_SIZE 0x1000

/* status / 100 by the reciprocal multiply; `low` receives the product's low
 * word, which is what is left in r2 afterwards. */
#define STATUS_CLASS(x, low) (low = (int)((long long)(x) * (long long)0x51eb851f), ((int)(((long long)(x) * (long long)0x51eb851f) >> 32) >> 5) + ((unsigned)(x) >> 31))
#define IS_SPACE(c) ((unsigned)(c) < 0x80 ? (target_020bf8e8[c] & 0x100) : 0)

/* GHTTPReceivingHeaders: receives until the empty line after the headers.
 * Status 1xx goes back to waiting for a status (or on to the post), 3xx
 * follows the Location line; otherwise Content-Length and chunked transfer
 * are noted and the rest is the start of the file. */
extern "C" void ghiDoReceivingHeaders(GHIConnection *connection)
{
    int hasCrlf = 1;
    int length;
    char *buffer = gsimalloc(RECEIVE_SIZE);

    if (!buffer) {
        connection->completed = 1;
        connection->result = GHTTPOutOfMemory;
        return;
    }
    length = RECEIVE_SIZE;
    int result = ghiDoReceive(connection, buffer, &length);
    if (result == GHIError || result == GHINoData)
        goto done;
    if (result == GHIRecvData) {
        if (connection->encryptor.engine) {
            if (!ghiAppendDataToBuffer(&connection->decodeBuffer, buffer, length))
                goto done;
            if (!ghiDecryptReceivedData(connection)) {
                connection->completed = 1;
                connection->result = GHTTPEncryptionError;
                goto done;
            }
        } else {
            if (!ghiAppendDataToBuffer(&connection->recvBuffer, buffer, length))
                goto done;
        }
    }
    {
        char *data = connection->recvBuffer.data;
        int index = connection->headerStringIndex;
        char *headers = data + index;
        char *end;
        int leftover = 0x51eb851f;
        int low;

        /* A 1xx status may come without any header line. */
        if (STATUS_CLASS(connection->statusCode, low) == 1 && (leftover = 2, 1) &&
            (strncmp(headers, str_crlf_020c4760, 2) == 0 ||
             strncmp(headers, str_lf_lf, 2) == 0)) {
            end = headers;
            hasCrlf = 0;
        } else {
            end = strstr(headers, str_crlf_crlf, leftover);
        }
        if (!end)
            end = strstr(headers, str_lf_lf, leftover);
        if (!end) {
            if (result == GHIConnClosed) {
                connection->completed = 1;
                connection->result = GHTTPBadResponse;
                connection->socketError = GOAGetLastError(connection->socket);
            }
            goto done;
        }
        if (hasCrlf == 1)
            end += 2;
        *end = 0;
        char *base = connection->recvBuffer.data;
        char *body = end + 2;
        int receivedLength = connection->recvBuffer.length;
        int headerLength = end - base + 1;
        connection->recvBuffer.length = headerLength;
        connection->recvBuffer.position = headerLength;
        int statusClass = STATUS_CLASS(connection->statusCode, low);
        int bodyLength = receivedLength - (body - base);

        if (statusClass == 1) {
            if (bodyLength) {
                memmove(connection->recvBuffer.data, body, bodyLength + 1);
                connection->recvBuffer.length = bodyLength;
            } else {
                ghiResetBuffer(&connection->recvBuffer);
            }
            if (connection->waitPostContinue) {
                connection->waitPostContinue = 0;
                connection->state = GHTTPPosting;
                ghiCallProgressCallback(connection, 0, 0);
            }
            connection->state = GHTTPReceivingStatus;
            ghiCallProgressCallback(connection, 0, 0);
            goto done;
        }
        if (statusClass == 3) {
            if (connection->redirectCount > GHI_MAX_REDIRECTS) {
                connection->completed = 1;
                connection->result = GHTTPFileNotFound;
                goto done;
            }
            char *location = strstr(headers, str_Location, low);
            if (location) {
                char *url = location + 9;
                while (IS_SPACE(*(signed char *)url))
                    url++;
                char *urlEnd = url;
                while (*(signed char *)urlEnd != 0 && !IS_SPACE(*(signed char *)urlEnd))
                    urlEnd++;
                *urlEnd = 0;
                if (*(signed char *)url == '/') {
                    /* a path on the same server */
                    int serverLength = strlen(connection->serverAddress);
                    int pathLength = strlen(url);
                    connection->redirectURL = gsimalloc(serverLength + 0xe + pathLength);
                    if (connection->redirectURL == 0) {
                        connection->completed = 1;
                        connection->result = GHTTPOutOfMemory;
                    }
                    OS_SPrintf(connection->redirectURL, str_http_s_d_s,
                               (int)connection->serverAddress, connection->serverPort, url);
                } else {
                    connection->redirectURL = nonport_goastrdup(url);
                    if (connection->redirectURL == 0) {
                        connection->completed = 1;
                        connection->result = GHTTPOutOfMemory;
                    }
                }
                goto done;
            }
        }
        char *contentLength = strstr(headers, str_Content_Length_020c4800, low);
        if (contentLength) {
            /* Sizes from 2147483647 on are refused. */
            char limit[11];
            for (int i = 0; i < 11; i++)
                limit[i] = str_2147483647[i];
            char *number = contentLength + 0x10;
            char *numberEnd = number;
            int limitLength = strlen(limit);
            while (numberEnd && *(signed char *)numberEnd != 0 &&
                   *(signed char *)numberEnd != '\n' && *(signed char *)numberEnd != '\r' &&
                   *(signed char *)numberEnd != ' ')
                numberEnd++;
            int digits = numberEnd - number;
            if (digits > limitLength) {
                connection->completed = 1;
                connection->result = GHTTPFileToBig;
                goto done;
            }
            if (limitLength == digits && strncmp(number, limit, digits) >= 0) {
                connection->completed = 1;
                connection->result = GHTTPFileToBig;
                goto done;
            }
            connection->totalSize = atoi(number);
            low = digits;
        }
        int isChunked = strstr(headers, str_Transfer_Encoding_chunked, low) != 0;
        connection->chunkedTransfer = isChunked;
        if (isChunked) {
            connection->chunkHeader[0] = 0;
            connection->chunkHeaderLength = 0;
            connection->chunkBytesLeft = 0;
            connection->chunkReadingState = 0;
        }
        if ((unsigned)(connection->type - GHIHEAD) <= 1) { /* GHIHEAD or GHIPOST */
            connection->completed = 1;
            goto done;
        }
        connection->state = GHTTPReceivingFile;
        if (contentLength && connection->totalSize == 0) {
            connection->completed = 1;
            goto done;
        }
        if (bodyLength > 0)
            ghiProcessIncomingFileData(connection, body, bodyLength);
    }
done:
    gsifree(buffer);
}
