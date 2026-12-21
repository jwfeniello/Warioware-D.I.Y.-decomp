/* GameSpy ghttp: first state of a request. */
#include "wwdiy/gamespy.h"

void SocketStartUp(void);
void ghiCallProgressCallback(GHIConnection *connection, const char *data, int length);
void ghttpSetRequestEncryptionEngine(int request, int engine);
extern int ghiParseURL(GHIConnection *connection);

/* GHTTPSocketInit: takes the URL apart and turns encryption on or off as it
 * asks for. */
void ghiDoSocketInit(GHIConnection *connection)
{
    ghiCallProgressCallback(connection, 0, 0);
    SocketStartUp();
    if (ghiParseURL(connection) == 0) {
        connection->completed = 1;
        connection->result = GHTTPParseURLFailed;
        return;
    }
    if (connection->protocol == GHIHttps &&
        connection->encryptor.engine == GHTTPEncryptionEngine_None)
        ghttpSetRequestEncryptionEngine(connection->request, GHTTPEncryptionEngine_GameSpy);
    else if (connection->protocol != GHIHttps &&
             connection->encryptor.engine != GHTTPEncryptionEngine_None)
        ghttpSetRequestEncryptionEngine(connection->request, GHTTPEncryptionEngine_None);
    connection->state = GHTTPHostLookup;
    ghiCallProgressCallback(connection, 0, 0);
}
