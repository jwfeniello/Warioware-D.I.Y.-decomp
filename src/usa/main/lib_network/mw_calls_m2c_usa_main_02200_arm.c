/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gsiMemoryCallbacksSet main_020511e0_usa_m2c
#define available_SendPacket main_020512c0_usa_m2c
#define gsiCoreAtExitShutdown main_02051614_usa_m2c
#define gsCryptRSAEncryptBuffer main_02051b3c_usa_m2c
#define gNonport target_021cca7c
#define gAvailableCheck target_021ccb78
#define gAvailableCheckPacket target_021ccb84
#define gAvailableCheckAddress target_021ccb7c
#define nonport_sendto target_02050140
#define current_time target_02050664
#define gsCryptRSAPKCS1EncryptBuffer target_02051b48
#define gsiGetStaticCore target_02051608
#define gsiDeleteCriticalSection target_02050544
/* NAMES END */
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
