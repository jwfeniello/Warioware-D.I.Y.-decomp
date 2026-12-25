/* GameSpy ghttp: start of a SSL session. */
#include "wwdiy/gamespy.h"

/* Every message starts with this. */
typedef struct SslRecordHeader {
    unsigned char contentType;           /* 0x00 */
    unsigned char versionMajor;          /* 0x01 */
    unsigned char versionMinor;          /* 0x02 */
    unsigned char length[2];             /* 0x03 of the rest, high byte first */
} SslRecordHeader;

typedef struct SslClientHello {
    SslRecordHeader header;              /* 0x00 */
    unsigned char handshakeType;         /* 0x05 */
    unsigned char length[3];             /* 0x06 of the rest, high byte first */
    unsigned char versionMajor;          /* 0x09 */
    unsigned char versionMinor;          /* 0x0A */
    unsigned char time[4];               /* 0x0B always 0 */
    unsigned char random[28];            /* 0x0F */
    unsigned char sessionIdLength;       /* 0x2B */
    unsigned short cipherSuitesLength;   /* 0x2C in bytes, high byte first */
    unsigned short cipherSuites[1];      /* 0x2E high byte first */
    unsigned char compressionMethodCount; /* 0x30 */
    unsigned char compressionMethods[1]; /* 0x31 */
} SslClientHello;
GAMESPY_FIELD(SslClientHello, cipherSuitesLength, 0x2C);
GAMESPY_CHECK(sizeof(SslClientHello) == 0x32);

#define SSL_CONTENT_HANDSHAKE 0x16
#define SSL_VERSION_MAJOR 3
#define SSL_VERSION_MINOR 0
#define SSL_HANDSHAKE_CLIENT_HELLO 1

extern const unsigned int gSslCipherSuite; /* cipher suite 4: RSA, RC4 (128 bit), MD5 */

void *gsimalloc(unsigned int size);
void *memset(void *memory, int value, unsigned long size);
void MD5Init(void *context);
int SHA1Reset(GSSHA1Context *context);
void ghiEncryptorWriteNBOLength(unsigned char *destination, int value, int size);
unsigned int current_time(void);
void Util_RandSeed(unsigned long seed);
int Util_RandInt(int low, int high);
void MD5Update(void *context, unsigned char *data, unsigned int length);
int SHA1Input(GSSHA1Context *context, const unsigned char *data, unsigned int length);
int ghiAppendDataToBuffer(GHIBuffer *buffer, const char *data, int length);

#pragma always_inline on

static inline unsigned short ToNetworkOrder(unsigned short value)
{
    return (unsigned short)(((value >> 8) & 0xff) | ((value << 8) & 0xff00));
}

/* Allocates the session's state and puts a SSL 3.0 ClientHello that offers one
 * cipher suite in the send buffer. */
GHIEncryptionResult ghiEncryptorSslInitFunc(GHIConnection *connection, GHIEncryptor *encryptor)
{
    SslClientHello hello;
    GHISslState *session;
    int i;

    if ((unsigned int)(connection->sendBuffer.size - connection->sendBuffer.length) <
        sizeof(hello))
        return GHIEncryptionResult_BufferTooSmall;
    encryptor->session = gsimalloc(sizeof(GHISslState));
    if (encryptor->session == 0)
        return GHIEncryptionResult_Error;
    memset(encryptor->session, 0, sizeof(GHISslState));
    session = encryptor->session;
    encryptor->initialized = 1;
    encryptor->sessionEstablished = 0;
    MD5Init(&session->handshakeMD5);
    SHA1Reset(&session->handshakeSHA1);

    hello.header.contentType = SSL_CONTENT_HANDSHAKE;
    hello.header.versionMajor = SSL_VERSION_MAJOR;
    hello.header.versionMinor = SSL_VERSION_MINOR;
    ghiEncryptorWriteNBOLength(hello.header.length, sizeof(hello) - sizeof(hello.header), 2);
    hello.handshakeType = SSL_HANDSHAKE_CLIENT_HELLO;
    hello.versionMajor = SSL_VERSION_MAJOR;
    hello.versionMinor = SSL_VERSION_MINOR;
    ghiEncryptorWriteNBOLength(hello.length, sizeof(hello) - sizeof(hello.header) - 4, 3);
    ghiEncryptorWriteNBOLength(hello.time, 0, 4);
    Util_RandSeed(current_time());
    for (i = 0; i < 28; i++)
        hello.random[i] = (unsigned char)Util_RandInt(0, 0xff);
    __memcpy(&session->clientRandom[0], &hello.time, 4);
    __memcpy(&session->clientRandom[4], &hello.random, 28);
    /* no session id, one cipher suite, no compression */
    hello.sessionIdLength = 0;
    hello.cipherSuitesLength = ToNetworkOrder(sizeof(hello.cipherSuites));
    hello.cipherSuites[0] = ToNetworkOrder(gSslCipherSuite);
    hello.compressionMethodCount = 1;
    hello.compressionMethods[0] = 0;

    MD5Update(&session->handshakeMD5, (unsigned char *)&hello + sizeof(SslRecordHeader),
              sizeof(hello) - sizeof(SslRecordHeader));
    SHA1Input(&session->handshakeSHA1, (unsigned char *)&hello + sizeof(SslRecordHeader),
              sizeof(hello) - sizeof(SslRecordHeader));
    if (ghiAppendDataToBuffer(&connection->sendBuffer, (char *)&hello, sizeof(hello)) == 0)
        return GHIEncryptionResult_BufferTooSmall;
    return GHIEncryptionResult_Success;
}
