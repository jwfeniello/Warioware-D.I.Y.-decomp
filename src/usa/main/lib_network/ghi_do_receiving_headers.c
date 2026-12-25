/* GameSpy ghttp: the header lines of an answer. */
#include "wwdiy/gamespy.h"

char *gsimalloc(int size);
void gsifree(void *memory);
GHIRecvResult ghiDoReceive(GHIConnection *connection, char *buffer, int *length);
GHTTPBool ghiAppendDataToBuffer(GHIBuffer *buffer, char *data, int length);
GHTTPBool ghiDecryptReceivedData(GHIConnection *connection);
GHTTPBool ghiProcessIncomingFileData(GHIConnection *connection, char *data, int length);
void ghiResetBuffer(GHIBuffer *buffer);
void ghiCallProgressCallback(GHIConnection *connection, const char *data, int length);
int GOAGetLastError(int socket);
char *nonport_goastrdup(const char *text);
int strncmp(const char *a, const char *b, unsigned long size);
char *strstr(const char *text, const char *part);
unsigned long strlen(const char *text);
void *memmove(void *destination, const void *source, unsigned long size);
int OS_SPrintf(char *destination, const char *format, ...);
int atoi(const char *text);
extern const char str_crlf_020c4760[];
extern const char str_lf_lf[];
extern const char str_crlf_crlf[];
extern const char str_Location[];
extern const char str_http_s_d_s[];
extern const char str_Content_Length_020c4800[];
extern const char str_Transfer_Encoding_chunked[];
extern const unsigned short gCharacterClasses[]; /* of ctype.h */

#define NULL 0
#define RECEIVE_SIZE 0x1000
#define CTYPE_SPACE 0x100

#pragma always_inline on

static inline int isspace(int c)
{
    return (c < 0 || c >= 0x80) ? 0 : (int)(gCharacterClasses[c] & CTYPE_SPACE);
}

/* GHTTPReceivingHeaders: receives until the empty line after the headers.
 * Status 1xx goes back to waiting for a status (or on to the post), 3xx
 * follows the Location line; otherwise Content-Length and chunked transfer
 * are noted and the rest is the start of the file. */
void ghiDoReceivingHeaders(GHIConnection *connection)
{
    char *buffer;
    int length;
    GHIRecvResult result;
    GHTTPBool hasHeaders = GHTTPTrue;
    char *headers;
    char *headersEnd;
    int headerLength;
    char *body;
    int bodyLength;
    char *contentLength;
    char *location;

    buffer = gsimalloc(RECEIVE_SIZE);
    if (buffer == NULL) {
        connection->completed = GHTTPTrue;
        connection->result = GHTTPOutOfMemory;
        return;
    }
    length = RECEIVE_SIZE;
    result = ghiDoReceive(connection, buffer, &length);
    if (result == GHIError || result == GHINoData)
        goto done;
    if (result == GHIRecvData) {
        if (connection->encryptor.engine != GHTTPEncryptionEngine_None) {
            if (!ghiAppendDataToBuffer(&connection->decodeBuffer, buffer, length))
                goto done;
            if (!ghiDecryptReceivedData(connection)) {
                connection->completed = GHTTPTrue;
                connection->result = GHTTPEncryptionError;
                goto done;
            }
        } else {
            if (!ghiAppendDataToBuffer(&connection->recvBuffer, buffer, length))
                goto done;
        }
    }

    headers = connection->recvBuffer.data + connection->headerStringIndex;
    /* A 1xx status may come without any header line. */
    if (connection->statusCode / 100 == 1 &&
        (strncmp(headers, str_crlf_020c4760, 2) == 0 || strncmp(headers, str_lf_lf, 2) == 0)) {
        headersEnd = headers;
        hasHeaders = GHTTPFalse;
    } else {
        headersEnd = strstr(headers, str_crlf_crlf);
    }
    if (headersEnd == NULL)
        headersEnd = strstr(headers, str_lf_lf);
    if (headersEnd != NULL) {
        if (hasHeaders == GHTTPTrue)
            headersEnd += 2;
        *headersEnd = '\0';
        body = headersEnd + 2;
        headerLength = headersEnd - connection->recvBuffer.data + 1;
        bodyLength = connection->recvBuffer.length - (body - connection->recvBuffer.data);
        connection->recvBuffer.position = connection->recvBuffer.length = headerLength;

        if (connection->statusCode / 100 == 1) {
            if (bodyLength != 0) {
                memmove(connection->recvBuffer.data, body, bodyLength + 1);
                connection->recvBuffer.length = bodyLength;
            } else {
                ghiResetBuffer(&connection->recvBuffer);
            }
            if (connection->waitPostContinue) {
                connection->waitPostContinue = GHTTPFalse;
                connection->state = GHTTPPosting;
                ghiCallProgressCallback(connection, NULL, 0);
            }
            connection->state = GHTTPReceivingStatus;
            ghiCallProgressCallback(connection, NULL, 0);
            goto done;
        }
        if (connection->statusCode / 100 == 3) {
            if (connection->redirectCount > GHI_MAX_REDIRECTS) {
                connection->completed = GHTTPTrue;
                connection->result = GHTTPFileNotFound;
                goto done;
            }
            location = strstr(headers, str_Location);
            if (location != NULL) {
                char *end;

                location += 9;
                while (isspace(*location))
                    location++;
                for (end = location; *end && !isspace(*end); end++) {
                }
                *end = '\0';
                if (*location == '/') {
                    /* a path on the same server */
                    int size = strlen(connection->serverAddress) + 14 + strlen(location);
                    connection->redirectURL = gsimalloc(size);
                    if (connection->redirectURL == NULL) {
                        connection->completed = GHTTPTrue;
                        connection->result = GHTTPOutOfMemory;
                    }
                    OS_SPrintf(connection->redirectURL, str_http_s_d_s,
                               connection->serverAddress, connection->serverPort, location);
                } else {
                    connection->redirectURL = nonport_goastrdup(location);
                    if (connection->redirectURL == NULL) {
                        connection->completed = GHTTPTrue;
                        connection->result = GHTTPOutOfMemory;
                    }
                }
                goto done;
            }
        }

        contentLength = strstr(headers, str_Content_Length_020c4800);
        if (contentLength != NULL) {
            /* Sizes from this one on are refused. */
            const char limit[] = "2147483647";
            char *number = contentLength + 16;
            char *end = number;
            int limitLength = strlen(limit);
            int digits;

            while (end && *end && *end != '\n' && *end != '\r' && *end != ' ')
                end++;
            digits = end - number;
            if (digits > limitLength) {
                connection->completed = GHTTPTrue;
                connection->result = GHTTPFileToBig;
                goto done;
            }
            if (limitLength == digits) {
                if (strncmp(number, limit, digits) >= 0) {
                    connection->completed = GHTTPTrue;
                    connection->result = GHTTPFileToBig;
                    goto done;
                }
            }
            connection->totalSize = atoi(number);
        }
        connection->chunkedTransfer =
            strstr(headers, str_Transfer_Encoding_chunked) != NULL ? GHTTPTrue : GHTTPFalse;
        if (connection->chunkedTransfer) {
            connection->chunkHeader[0] = '\0';
            connection->chunkHeaderLength = 0;
            connection->chunkBytesLeft = 0;
            connection->chunkReadingState = 0;
        }
        if (connection->type == GHIHEAD || connection->type == GHIPOST) {
            connection->completed = GHTTPTrue;
            goto done;
        }
        connection->state = GHTTPReceivingFile;
        if (contentLength != NULL && connection->totalSize == 0) {
            connection->completed = GHTTPTrue;
            goto done;
        }
        if (bodyLength > 0)
            ghiProcessIncomingFileData(connection, body, bodyLength);
    } else if (result == GHIConnClosed) {
        connection->completed = GHTTPTrue;
        connection->result = GHTTPBadResponse;
        connection->socketError = GOAGetLastError(connection->socket);
    }
done:
    gsifree(buffer);
}
