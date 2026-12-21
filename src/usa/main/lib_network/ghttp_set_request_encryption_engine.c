/* GameSpy ghttp: choice of a request's encryption. */
#include "wwdiy/gamespy.h"

extern GHIConnection *ghiRequestToConnection(int request);
extern int ghiEncryptorSslInitFunc();
extern int ghiEncryptorSslCleanupFunc();
extern int ghiEncryptorSslEncryptFunc();
extern int ghiEncryptorSslDecryptFunc();
extern int strncmp(const char *a, const char *b, unsigned int size);
extern char str_https_020c440c[]; /* "https://" */

#define HTTPS_PREFIX_LENGTH 8

/* Sets the encryption engine (GHTTPEncryptionEngine_*) of a request that has
 * not started a session; every engine but None is GameSpy's own SSL here.
 * Returns 0 if it cannot be changed, or for None on an https URL. */
int ghttpSetRequestEncryptionEngine(int request, int engine)
{
    GHIConnection *connection = ghiRequestToConnection(request);

    if (connection == 0)
        return 0;
    if (connection->encryptor.engine == engine)
        return 1;
    if (connection->encryptor.session != 0 && connection->encryptor.engine != engine)
        return 0;
    if (engine == GHTTPEncryptionEngine_None &&
        strncmp(connection->URL, str_https_020c440c, HTTPS_PREFIX_LENGTH) == 0)
        return 0;
    connection->encryptor.engine = engine;
    if (engine == GHTTPEncryptionEngine_None) {
        connection->encryptor.session = 0;
        return 1;
    }
    connection->encryptor.session = 0;
    connection->encryptor.init = ghiEncryptorSslInitFunc;
    connection->encryptor.cleanup = ghiEncryptorSslCleanupFunc;
    connection->encryptor.encrypt = ghiEncryptorSslEncryptFunc;
    connection->encryptor.decrypt = ghiEncryptorSslDecryptFunc;
    connection->encryptor.initialized = 0;
    connection->encryptor.sessionEstablished = 0;
    return 1;
}
