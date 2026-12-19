/* GameSpy GP: end of the connection. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gpiDisconnect main_02062cfc_usa_m2c_repaired_sweep_sp2p4_byte
#define gsifree target_0205122c
#define gpiAppendStringToBuffer target_02060b9c
#define str_CM_020c5078 target_020c5078
#define str_final_020c4f40 target_020c4f40
#define str_logout_sesskey target_020c5064
#define gsUdpEngineIsInitialized target_02054564
#define gsUdpEngineShutdown target_02054b08
#define gsUdpEngineRemoveMsgHandler target_02054c74
#define gsUdpEngineNoMoreMsgHandlers target_02054d1c
#define gsUdpEngineNoApp target_02054d4c
#define gpiSendFromBuffer target_02060f68
#define gpiDisconnectCleanupProfile target_02062b8c
#define gpiProfileMap target_0206723c_a1647642489
#define gpiDestroyPeer target_02066350_a2
#define nonport_closesocket target_02050014
#define nonport_shutdown target_02050028
#define gpiAppendIntToBuffer target_02060bcc
#define gpiRemoveOperation target_02065700
/* NAMES END */
#include "wwdiy/gamespy.h"

#define NULL 0

extern char str_CM_020c5078[]; /* "CM", a name for the log */
extern char str_final_020c4f40[];
extern char str_logout_sesskey[];
int gsUdpEngineIsInitialized(void);
int gsUdpEngineShutdown(void);
int gsUdpEngineRemoveMsgHandler(char *header);
int gsUdpEngineNoMoreMsgHandlers(void);
int gsUdpEngineNoApp(void);
int gpiSendFromBuffer(GPIConnection **connection, int socket, GPIBuffer *buffer,
                      int *isClosed, int clipSentData, const char *name);
int gpiDisconnectCleanupProfile(GPIConnection **connection, GPIProfile *profile);
int gpiProfileMap(GPIConnection **connection,
                  int (*function)(GPIConnection **, GPIProfile *), int data);
void gpiDestroyPeer(GPIConnection **connection, GPIPeer *peer);
void nonport_closesocket(int socket);
void nonport_shutdown(int socket, int how);
void gsifree(void *memory);
void gpiAppendStringToBuffer(GPIConnection **connection, GPIBuffer *buffer, const char *text);
void gpiAppendIntToBuffer(GPIConnection **connection, GPIBuffer *buffer, int value);
void gpiRemoveOperation(GPIConnection **connection, GPIOperation *operation);

/* Closes the connection, with a \logout\ message first if tellServer is set,
 * and frees buffers, operations, peers and profiles. The UDP engine is shut
 * down too if GP was its last user. */
void gpiDisconnect(GPIConnection **connection, int tellServer)
{
    GPIConnection *client = *connection;
    GPIPeer *peer;
    GPIPeer *done;
    int isClosed;

    if (client->connectState == GPI_DISCONNECTED)
        return;
    if (client->connectState != GPI_NOT_CONNECTED) {
        if (tellServer != 0 && client->connectState == GPI_CONNECTED) {
            gpiAppendStringToBuffer(connection, &client->outputBuffer, str_logout_sesskey);
            gpiAppendIntToBuffer(connection, &client->outputBuffer, client->sessionKey);
            gpiAppendStringToBuffer(connection, &client->outputBuffer, str_final_020c4f40);
        }
        gpiSendFromBuffer(connection, client->socket, &client->outputBuffer, &isClosed, 1,
                          str_CM_020c5078);
        if (client->socket != GS_NO_SOCKET) {
            nonport_shutdown(client->socket, GS_SHUTDOWN_BOTH);
            nonport_closesocket(client->socket);
            client->socket = GS_NO_SOCKET;
        }
        client->connectState = GPI_DISCONNECTED;
        client->userId = 0;
        client->profileId = 0;
    }
    if (gsUdpEngineIsInitialized() != 0) {
        gsUdpEngineRemoveMsgHandler(client->udpHeader);
        if (gsUdpEngineNoMoreMsgHandlers() != 0 && gsUdpEngineNoApp() != 0)
            gsUdpEngineShutdown();
    }
    gsifree(client->socketBuffer.buffer);
    client->socketBuffer.buffer = NULL;
    gsifree(client->inputBuffer);
    client->inputBuffer = NULL;
    gsifree(client->outputBuffer.buffer);
    client->outputBuffer.buffer = NULL;
    gsifree(client->updateproBuffer.buffer);
    client->updateproBuffer.buffer = NULL;
    gsifree(client->updateuiBuffer.buffer);
    client->updateuiBuffer.buffer = NULL;
    while (client->operations != NULL)
        gpiRemoveOperation(connection, client->operations);
    client->operations = NULL;
    peer = client->peers;
    while (peer != NULL) {
        done = peer;
        peer = peer->next;
        gpiDestroyPeer(connection, done);
    }
    client->peers = NULL;
    /* The loop stops at every profile that is removed: start it again. */
    while (gpiProfileMap(connection, gpiDisconnectCleanupProfile, 0) == 0) {
    }
}
