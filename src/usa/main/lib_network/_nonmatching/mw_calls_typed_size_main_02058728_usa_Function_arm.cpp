/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ghiEncryptorSslInitFunc main_02058728_usa_Function
#define ghiEncryptorWriteNBOLength target_02058030
#define gSslCipherSuite target_020ba5e0
#define gsimalloc target_020511fc
#define memset target_020a8cb0
#define MD5Init target_0208766c
#define SHA1Reset target_0205330c
#define current_time target_02050664
#define Util_RandSeed target_02050bc4
#define Util_RandInt target_02050be0
#define MD5Update target_02087678
#define SHA1Input target_0205340c
#define ghiAppendDataToBuffer target_02056f1c
/* NAMES END */
/* GameSpy ghttp: start of a SSL session. Draft: the build uses the retail
 * code; the order of some stack writes differs. */
#include "wwdiy/gamespy.h"

extern unsigned int gSslCipherSuite; /* cipher suite 4: RSA, RC4 (128 bit), MD5 */

extern "C" GHISslState *gsimalloc(unsigned int size);
extern "C" void memset(void *memory, int value, unsigned int size);
extern "C" void MD5Init(void *context);
extern "C" void SHA1Reset(GSSHA1Context *context);
extern "C" void ghiEncryptorWriteNBOLength(unsigned char *destination, int value, int size);
extern "C" void current_time(void);
extern "C" void Util_RandSeed(void);
extern "C" unsigned char Util_RandInt(int low, int high);
extern "C" void MD5Update(void *context, unsigned char *data, int length);
extern "C" void SHA1Input(GSSHA1Context *context, unsigned char *data, int length);
extern "C" int ghiAppendDataToBuffer(GHIBuffer *buffer, unsigned char *data, int length);

#define HELLO_LENGTH 0x32         /* the record with its 5 byte header */
#define HELLO_MESSAGE_LENGTH 0x2D /* the handshake message in it */

/* Allocates the session's state and puts a SSL 3.0 ClientHello that offers one
 * cipher suite in the send buffer. Returns a GHIEncryptionResult. */
extern "C" int ghiEncryptorSslInitFunc(GHIConnection *connection, GHIEncryptor *encryptor)
{
    unsigned char hello[HELLO_LENGTH];
    GHISslState *session;
    int i;
    unsigned short cipherSuite;

    if ((unsigned int)(connection->sendBuffer.size - connection->sendBuffer.length) <
        HELLO_LENGTH)
        return GHIEncryptionResult_BufferTooSmall;
    session = gsimalloc(sizeof(GHISslState));
    encryptor->session = session;
    if (session == 0)
        return GHIEncryptionResult_Error;
    memset(session, 0, sizeof(GHISslState));
    session = encryptor->session;
    encryptor->initialized = 1;
    encryptor->sessionEstablished = 0;
    MD5Init(session->handshakeMD5);
    SHA1Reset(&session->handshakeSHA1);
    /* record: handshake, version 3.0, length */
    hello[0] = 0x16;
    hello[1] = 3;
    hello[2] = 0;
    ghiEncryptorWriteNBOLength(hello + 3, HELLO_MESSAGE_LENGTH, 2);
    /* message: ClientHello, length, version, time, random bytes */
    hello[5] = 1;
    hello[10] = 0;
    hello[9] = 3;
    ghiEncryptorWriteNBOLength(hello + 6, 0x29, 3);
    ghiEncryptorWriteNBOLength(hello + 0xb, 0, 4);
    current_time();
    Util_RandSeed();
    for (i = 0; i < 0x1c; i++)
        hello[0xf + i] = Util_RandInt(0, 0xff);
    for (i = 0; i < 4; i++)
        session->clientRandom[i] = hello[0xb + i];
    for (i = 0; i < 0x1c; i++)
        session->clientRandom[4 + i] = hello[0xf + i];
    /* no session id, one cipher suite, no compression */
    cipherSuite = (unsigned short)gSslCipherSuite;
    hello[0x2b] = 0;
    *(unsigned short *)(hello + 0x2c) = 0x200;
    *(unsigned short *)(hello + 0x2e) =
        (unsigned short)(((cipherSuite >> 8) & 0xff) | ((cipherSuite << 8) & 0xff00));
    hello[0x30] = 1;
    hello[0x31] = 0;
    MD5Update(session->handshakeMD5, hello + 5, HELLO_MESSAGE_LENGTH);
    SHA1Input(&session->handshakeSHA1, hello + 5, HELLO_MESSAGE_LENGTH);
    if (ghiAppendDataToBuffer(&connection->sendBuffer, hello, HELLO_LENGTH) == 0)
        return GHIEncryptionResult_BufferTooSmall;
    return GHIEncryptionResult_Success;
}
