/* GameSpy ghttp: end and redirection of a request. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ghiFreeConnection main_02057bc0_usa_m2c_abi_sweep_sp2p4_byte
#define ghiRedirectConnection main_02057dc8_usa_m2c_abi_sweep_sp2p4_byte
#define gsifree target_0205122c
#define ghiFreeBuffer target_02056ee4
#define ghiResetBuffer target_02057304
#define ghiConnectionList target_021ccd6c
#define nonport_closesocket target_02050014
#define nonport_shutdown target_02050028
#define str_https_020c4400 target_020c4400
#define gsiCancelResolvingHostname target_020505c4
#define ghiLock target_02057564
#define ghiUnlock target_02057568
#define ghiPostCleanupState target_0205ada4
#define ghiIsPostAutoFree target_0205a618
#define ghiFreePost target_0205a620
#define strncmp target_020ab684
/* NAMES END */
#include "wwdiy/gamespy.h"

#define NULL 0

extern GHIConnectionList ghiConnectionList;
extern char str_https_020c4400[]; /* "https://" */

void nonport_closesocket(int socket);
void nonport_shutdown(int socket, int how);
void gsiCancelResolvingHostname(GSResolveHandle *handle);
void gsifree(void *memory);
void ghiFreeBuffer(GHIBuffer *buffer);
void ghiResetBuffer(GHIBuffer *buffer);
void ghiLock(void);
void ghiUnlock(void);
void ghiPostCleanupState(GHIConnection *connection);
int ghiIsPostAutoFree(GHIPost *post);
void ghiFreePost(GHIPost *post);
int strncmp(const char *a, const char *b, unsigned int size);

#define HTTPS_PREFIX_LENGTH 8

/* Closes a request's socket, frees what it holds and gives its slot back.
 * Returns 0 if it is not a request in use. */
int ghiFreeConnection(GHIConnection *connection)
{
    if (connection == NULL)
        return 0;
    if (connection->inUse == 0)
        return 0;
    if (connection->request < 0)
        return 0;
    if (connection->request >= ghiConnectionList.count)
        return 0;
    ghiLock();
    gsifree(connection->URL);
    gsifree(connection->serverAddress);
    gsifree(connection->requestPath);
    gsifree(connection->sendHeaders);
    gsifree(connection->redirectURL);
    gsifree(connection->proxyServer);
    if (connection->socket != GS_NO_SOCKET) {
        nonport_shutdown(connection->socket, GS_SHUTDOWN_BOTH);
        nonport_closesocket(connection->socket);
    }
    ghiFreeBuffer(&connection->sendBuffer);
    ghiFreeBuffer(&connection->encodeBuffer);
    ghiFreeBuffer(&connection->recvBuffer);
    ghiFreeBuffer(&connection->decodeBuffer);
    ghiFreeBuffer(&connection->getFileBuffer);
    if (connection->postStates != NULL)
        ghiPostCleanupState(connection);
    if (connection->post != NULL && ghiIsPostAutoFree(connection->post) != 0) {
        ghiFreePost(connection->post);
        connection->post = NULL;
    }
    if (connection->encryptor.initialized != 0) {
        if (connection->encryptor.cleanup != NULL)
            connection->encryptor.cleanup(connection, &connection->encryptor);
        connection->encryptor.initialized = 0;
    }
    connection->inUse = 0;
    ghiConnectionList.used--;
    ghiUnlock();
    return 1;
}

/* Starts a request over with the URL the server sent it to. */
void ghiRedirectConnection(GHIConnection *connection)
{
    connection->state = GHTTPSocketInit;
    if (connection->lookup != NULL) {
        gsiCancelResolvingHostname(connection->lookup);
        gsifree(connection->lookup);
        connection->lookup = NULL;
    }
    gsifree(connection->URL);
    connection->URL = connection->redirectURL;
    connection->redirectURL = NULL;
    gsifree(connection->serverAddress);
    connection->serverAddress = NULL;
    connection->serverIP = 0;
    connection->serverPort = 0;
    gsifree(connection->requestPath);
    connection->requestPath = NULL;
    nonport_shutdown(connection->socket, GS_SHUTDOWN_BOTH);
    nonport_closesocket(connection->socket);
    connection->socket = GS_NO_SOCKET;
    ghiResetBuffer(&connection->sendBuffer);
    ghiResetBuffer(&connection->encodeBuffer);
    ghiResetBuffer(&connection->recvBuffer);
    ghiResetBuffer(&connection->decodeBuffer);
    connection->statusMajorVersion = 0;
    connection->statusMinorVersion = 0;
    connection->statusCode = 0;
    connection->statusStringIndex = 0;
    connection->headerStringIndex = 0;
    connection->connectionClosed = 0;
    if (connection->encryptor.initialized != 0) {
        if (connection->encryptor.cleanup != NULL)
            connection->encryptor.cleanup(connection, &connection->encryptor);
        connection->encryptor.initialized = 0;
        if (strncmp(str_https_020c4400, connection->URL, HTTPS_PREFIX_LENGTH) != 0) {
            connection->encryptor.engine = GHTTPEncryptionEngine_None;
            connection->encryptor.session = NULL;
        }
    }
    connection->redirectCount++;
}
