/* GameSpy ghttp: first state of a request. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ghiDoSocketInit main_0205be6c_usa_context
#define ghiCallProgressCallback target_020574bc
#define ghttpSetRequestEncryptionEngine target_02057f68
#define SocketStartUp target_0205065c
#define ghiParseURL target_0205bcec
/* NAMES END */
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
