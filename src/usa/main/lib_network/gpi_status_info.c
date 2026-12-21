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
