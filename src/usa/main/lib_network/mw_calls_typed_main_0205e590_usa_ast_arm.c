/* GameSpy GP: the connection to the presence server ("connection manager"). */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gpiProcessConnectionManager main_0205e590_usa_ast
#define strncmp target_020ab684
#define strstr target_020ab7b4
#define gpiCallErrorCallback target_02061350
#define gpiSetError target_0206a23c
#define str_CM_020c4958 target_020c4958
#define str_final_020c4988 target_020c4988
#define str_lt_020c49b8 target_020c49b8
#define gsPlatformUtil_msleep target_020506bc
#define gpiAddLocalInfo target_02063a80
#define gpiSetErrorString target_0206a260
#define memcpy target_020a8c44
#define memmove target_020a8c64
#define str_There_was_an_error_reading_from_the_server_020c495c target_020c495c
#define str_Out_of_memory_020c4990 target_020c4990
#define str_The_server_has_closed_the_connection target_020c49c8
#define str_id_020c49a0 target_020c49a0
#define str_bm_020c49a8 target_020c49a8
#define str_ka_020c49b0 target_020c49b0
#define str_bsi target_020c49c0
#define str_ka_final target_020c49f0
#define current_time target_02050664
#define gpiProcessRecvBuddyMessage target_0205eb30
#define gpiProcessRecvBuddyStatusInfo target_0205f760
#define gpiRecvToBuffer target_02060e18
#define gpiSendFromBuffer target_02060f68
#define gpiFindOperationByID target_02065750
#define gpiOperationsAreBlocking target_0206579c
#define gpiProcessOperation target_020657d8
#define gpiCheckForError target_02069ee4
#define gpiValueForKey target_02069fbc
#define atoi target_020ad0a4
#define gsirealloc target_02051214
#define gpiAppendStringToBuffer target_02060b9c
/* NAMES END */
#include "wwdiy/gamespy.h"

void gsPlatformUtil_msleep(int milliseconds);
void gpiCallErrorCallback(GPIConnection **connection, int result, int isFatal);
void gpiAddLocalInfo(GPIConnection **connection, GPIBuffer *buffer);
void gpiSetError(GPIConnection **connection, int errorCode, const char *text);
void gpiSetErrorString(GPIConnection **connection, const char *text);
void memcpy(void *destination, const void *source, unsigned int size);
void memmove(void *destination, const void *source, unsigned int size);
extern char str_CM_020c4958[]; /* "CM", a name for the log */
extern char str_There_was_an_error_reading_from_the_server_020c495c[];
extern char str_Out_of_memory_020c4990[];
extern char str_The_server_has_closed_the_connection[];
extern char str_final_020c4988[]; /* "\final\", the end of a message */
extern char str_id_020c49a0[];
extern char str_bm_020c49a8[];
extern char str_ka_020c49b0[];
extern char str_lt_020c49b8[];
extern char str_bsi[];
extern char str_ka_final[];
int current_time(void);
int gpiProcessRecvBuddyMessage(GPIConnection **connection, char *message);
int gpiProcessRecvBuddyStatusInfo(GPIConnection **connection, char *message);
int gpiRecvToBuffer(GPIConnection **connection, int socket, GPIBuffer *buffer,
                    int *bytesRead, int *isClosed, const char *name);
int gpiSendFromBuffer(GPIConnection **connection, int socket, GPIBuffer *buffer,
                      int *isClosed, int clipSentData, const char *name);
int gpiFindOperationByID(GPIConnection **connection, GPIOperation **operation, int id);
int gpiOperationsAreBlocking(GPIConnection **connection);
int gpiProcessOperation(GPIConnection **connection, GPIOperation *operation, char *message);
int gpiCheckForError(GPIConnection **connection, char *message, int callCallback);
int gpiValueForKey(char *message, const char *key, char *value, int size);
int strncmp(const char *a, const char *b, unsigned int size);
int atoi(const char *text);
char *gsirealloc(char *memory, unsigned int size);
char *strstr(const char *text, const char *part);
void gpiAppendStringToBuffer(GPIConnection **connection, GPIBuffer *buffer, const char *text);

#define INPUT_BUFFER_INCREMENT 0x800
#define FINAL_LENGTH 7
#define ID_LENGTH 4
#define BLOCKING_DELAY 10 /* ms */

/* Sends the queued messages, then receives and handles what the server sent:
 * the answer to an operation (it has an \id\), an error, a buddy message
 * (\bm\), a keep alive (\ka\), a login ticket (\lt\) or a buddy's status
 * (\bsi\). Goes on as long as an operation blocks. After two minutes without
 * traffic it sends a keep alive of its own. */
int gpiProcessConnectionManager(GPIConnection **connection)
{
    GPIOperation *operation;
    int length;
    int isClosed;
    GPIConnection *client;
    int result;
    int isBlocking;
    int now;
    int size;
    char *answerId;
    char *newBuffer;
    char *message;
    char *next;
    char *end;

    isClosed = 0;
    client = *connection;
    now = current_time();
    do {
        gpiAddLocalInfo(connection, &client->outputBuffer);
        if (client->outputBuffer.length > 0)
            client->keepAliveTime = now;
        result = gpiSendFromBuffer(connection, client->socket, &client->outputBuffer,
                                   &isClosed, 1, str_CM_020c4958);
        if (result != GP_NO_ERROR)
            return result;
        result = gpiRecvToBuffer(connection, client->socket, &client->socketBuffer,
                                 &length, &isClosed, str_CM_020c4958);
        if (result != GP_NO_ERROR) {
            if (result != GP_NETWORK_ERROR)
                return result;
            gpiSetError(connection, GP_NETWORK,
                        str_There_was_an_error_reading_from_the_server_020c495c);
            gpiCallErrorCallback(connection, GP_NETWORK_ERROR, GP_FATAL);
            return GP_NETWORK_ERROR;
        }
        for (end = strstr(client->socketBuffer.buffer, str_final_020c4988); end != 0;
             end = strstr(client->socketBuffer.buffer, str_final_020c4988)) {
            /* Take one message out of the received text. */
            client->keepAliveTime = now;
            *end = 0;
            size = end - client->socketBuffer.buffer;
            length = size;
            if (size > client->inputBufferSize) {
                if (size < INPUT_BUFFER_INCREMENT)
                    size = INPUT_BUFFER_INCREMENT;
                client->inputBufferSize += size;
                newBuffer = gsirealloc(client->inputBuffer, client->inputBufferSize + 1);
                if (newBuffer == 0) {
                    gpiSetErrorString(connection, str_Out_of_memory_020c4990);
                    return GP_MEMORY_ERROR;
                }
                client->inputBuffer = newBuffer;
            }
            memcpy(client->inputBuffer, client->socketBuffer.buffer, length + 1);
            next = end + FINAL_LENGTH;
            client->socketBuffer.length -= next - client->socketBuffer.buffer;
            memmove(client->socketBuffer.buffer, next, client->socketBuffer.length + 1);

            message = client->inputBuffer;
            answerId = strstr(message, str_id_020c49a0);
            if (answerId != 0) {
                if (gpiFindOperationByID(connection, &operation,
                                         atoi(answerId + ID_LENGTH)) != 0) {
                    result = gpiProcessOperation(connection, operation, client->inputBuffer);
                    if (result != GP_NO_ERROR)
                        return result;
                }
            } else {
                if (gpiCheckForError(connection, message, 1) != 0)
                    return GP_SERVER_ERROR;
                message = client->inputBuffer;
                if (strncmp(message, str_bm_020c49a8, 4) == 0) {
                    result = gpiProcessRecvBuddyMessage(connection, message);
                    if (result != GP_NO_ERROR)
                        return result;
                } else if (strncmp(message, str_ka_020c49b0, 4) == 0) {
                    /* keep alive: nothing to do */
                } else if (strncmp(message, str_lt_020c49b8, 4) == 0) {
                    gpiValueForKey(message, str_lt_020c49b8, client->loginTicket,
                                   GP_LOGIN_TICKET_LENGTH);
                } else if (strncmp(message, str_bsi, 5) == 0) {
                    result = gpiProcessRecvBuddyStatusInfo(connection, message);
                    if (result != GP_NO_ERROR)
                        return result;
                }
            }
        }
        if (isClosed != 0 && client->connectState != GPI_PROFILE_DELETING) {
            gpiSetError(connection, GP_CONNECTION_CLOSED,
                        str_The_server_has_closed_the_connection);
            gpiCallErrorCallback(connection, GP_NETWORK_ERROR, GP_FATAL);
            return GP_NO_ERROR;
        }
        isBlocking = gpiOperationsAreBlocking(connection);
        if (isBlocking != 0)
            gsPlatformUtil_msleep(BLOCKING_DELAY);
    } while (isBlocking != 0);
    if (now - (unsigned int)client->keepAliveTime > GPI_KEEP_ALIVE_DELAY) {
        gpiAppendStringToBuffer(connection, &client->outputBuffer, str_ka_final);
        client->keepAliveTime = now;
    }
    return GP_NO_ERROR;
}
