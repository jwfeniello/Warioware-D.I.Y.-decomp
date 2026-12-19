/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gpiCheckConnect main_02062b18_usa_m2c
#define gpiAddLocalInfo main_02063a80_usa_m2c
#define gpiStatusInfoKeysDestroy main_02064cf4_usa_m2c
#define gpiStatusInfoKeyCompFunc main_02064d18_usa_m2c
#define gpiAppendStringToBuffer target_02060b9c
#define gpiAppendIntToBuffer target_02060bcc
#define str_final_020c51fc target_020c51fc
#define ArrayFree target_0204f7b8
#define gpiCallErrorCallback target_02061350
#define gpiSetError target_0206a23c
#define strcmp target_020ab570
#define str_The_server_has_refused_the_connection target_020c503c
#define str_updatepro_sesskey target_020c51d8
#define str_partnerid_020c51f0 target_020c51f0
#define str_updateui_sesskey target_020c5204
#define gpiCheckSocketConnect target_0206a028
#define gpiSendLocalInfo target_02063b68
#define gpiSendUserInfo target_02063ba8
/* NAMES END */
/* GameSpy GP: waiting for the connection, sending changed profile fields, and
 * the extra status keys. */
#include "wwdiy/gamespy.h"

void ArrayFree(GSArray *array);
void gpiAppendStringToBuffer(GPIConnection **connection, GPIBuffer *buffer, const char *text);
void gpiAppendIntToBuffer(GPIConnection **connection, GPIBuffer *buffer, int value);
void gpiCallErrorCallback(GPIConnection **connection, int result, int isFatal);
void gpiSetError(GPIConnection **connection, int errorCode, const char *text);
int strcmp(const char *a, const char *b);
extern char str_The_server_has_refused_the_connection[];
extern char str_updatepro_sesskey[];
extern char str_partnerid_020c51f0[];
extern char str_final_020c51fc[];
extern char str_updateui_sesskey[];
int gpiCheckSocketConnect(GPIConnection **connection, int socket, int *state);

/* Goes on to the login once the socket is connected. */
int gpiCheckConnect(GPIConnection **connection)
{
    int state;
    GPIConnection *client = *connection;
    int result = gpiCheckSocketConnect(connection, client->socket, &state);

    if (result != GP_NO_ERROR)
        return result;
    if (state == GPI_SOCKET_DISCONNECTED) {
        gpiSetError(connection, GP_LOGIN_CONNECTION_FAILED,
                    str_The_server_has_refused_the_connection);
        gpiCallErrorCallback(connection, GP_SERVER_ERROR, GP_FATAL);
        return GP_SERVER_ERROR;
    }
    if (state == GPI_SOCKET_NOT_CONNECTED)
        return GP_NO_ERROR;
    client->connectState = GPI_NEGOTIATING;
    return GP_NO_ERROR;
}

/* Moves the fields that gpiSendLocalInfo and gpiSendUserInfo collected to the
 * output as one \updatepro\ and one \updateui\ message. */
int gpiAddLocalInfo(GPIConnection **connection, GPIBuffer *buffer)
{
    GPIConnection *client = *connection;

    if (client->updateproBuffer.length > 0) {
        gpiAppendStringToBuffer(connection, buffer, str_updatepro_sesskey);
        gpiAppendIntToBuffer(connection, buffer, client->sessionKey);
        gpiAppendStringToBuffer(connection, buffer, client->updateproBuffer.buffer);
        gpiAppendStringToBuffer(connection, buffer, str_partnerid_020c51f0);
        gpiAppendIntToBuffer(connection, buffer, client->partnerId);
        gpiAppendStringToBuffer(connection, buffer, str_final_020c51fc);
        client->updateproBuffer.length = 0;
    }
    if (client->updateuiBuffer.length > 0) {
        gpiAppendStringToBuffer(connection, buffer, str_updateui_sesskey);
        gpiAppendIntToBuffer(connection, buffer, client->sessionKey);
        gpiAppendStringToBuffer(connection, buffer, client->updateuiBuffer.buffer);
        gpiAppendStringToBuffer(connection, buffer, str_final_020c51fc);
        client->updateuiBuffer.length = 0;
    }
    return GP_NO_ERROR;
}

void gpiStatusInfoKeysDestroy(GPIConnection **connection)
{
    GPIConnection *client = *connection;

    if (client->extendedInfoKeys == 0)
        return;
    ArrayFree(client->extendedInfoKeys);
    client->extendedInfoKeys = 0;
}

int gpiStatusInfoKeyCompFunc(const GPIKey *a, const GPIKey *b)
{
    return strcmp(a->name, b->name);
}
