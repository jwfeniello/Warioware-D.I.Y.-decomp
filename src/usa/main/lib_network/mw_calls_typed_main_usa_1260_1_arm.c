/* GameSpy ghttp: end of a SSL session. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ghiEncryptorSslCleanupFunc main_02058930_usa_typed
#define gsifree target_0205122c
/* NAMES END */
#include "wwdiy/gamespy.h"

extern void gsifree(void *memory);

int ghiEncryptorSslCleanupFunc(GHIConnection *connection, GHIEncryptor *encryptor)
{
    if (encryptor != 0) {
        if (encryptor->session != 0) {
            gsifree(encryptor->session);
            encryptor->session = 0;
        }
        encryptor->initialized = 0;
        encryptor->sessionEstablished = 0;
    }
    return GHIEncryptionResult_Success;
}
