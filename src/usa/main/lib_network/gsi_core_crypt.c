/* GameSpy common: memory callbacks, the availability check's question, and
 * two one line wrappers. */
#include "wwdiy/gamespy.h"

extern GSNonportState gNonport;
extern GSAvailableCheck gAvailableCheck;
extern unsigned char gAvailableCheckPacket[];
extern unsigned char gAvailableCheckAddress[];

int nonport_sendto(int socket, const void *data, int length, int flags,
                   const void *address, int addressLength);
unsigned int current_time(void);
int gsCryptRSAPKCS1EncryptBuffer(const void *key, const unsigned char *text,
                                 unsigned int length, unsigned char *encrypted);
GSCore *gsiGetStaticCore(void);
void gsiDeleteCriticalSection(void *lock);

/* Sets the allocator the whole SDK uses. */
void gsiMemoryCallbacksSet(void *(*mallocCallback)(unsigned int),
                           void (*freeCallback)(void *),
                           void *(*reallocCallback)(void *, unsigned int),
                           void *(*memalignCallback)(unsigned int, unsigned int))
{
    gNonport.mallocCallback = mallocCallback;
    gNonport.freeCallback = freeCallback;
    gNonport.reallocCallback = reallocCallback;
    gNonport.memalignCallback = memalignCallback;
}

/* Sends the question whether the game's services are up and notes when. */
void available_SendPacket(void)
{
    nonport_sendto(gAvailableCheck.socket, gAvailableCheckPacket,
                   gAvailableCheck.packetSize, 0, gAvailableCheckAddress, 8);
    gAvailableCheck.sendTime = current_time();
}

/* Runs at program exit. */
void gsiCoreAtExitShutdown(void)
{
    gsiDeleteCriticalSection(gsiGetStaticCore()->queueLock);
}

/* Encrypts a short text with an RSA public key. */
int gsCryptRSAEncryptBuffer(const void *key, const unsigned char *text,
                            unsigned int length, unsigned char *encrypted)
{
    return gsCryptRSAPKCS1EncryptBuffer(key, text, length, encrypted);
}
