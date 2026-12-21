/* GameSpy common: socket options, the lock functions and the random seed. */
#include "wwdiy/gamespy.h"

extern GSNonportState gNonport;
extern unsigned int gNonportRandom;

int RecordErrorCode(int result, int error);
void gsifree(void *memory);
void OS_Sleep(int milliseconds);
void OS_InitMutex(void *mutex);
void OS_LockMutex(void *mutex);
void OS_UnlockMutex(void *mutex);
int SOC_Fcntl(int socket, int command, int flags);
int SOC_InetAtoN(const char *text, unsigned int *address);

#define SOC_F_GETFL 3
#define SOC_F_SETFL 4
#define SOC_O_NONBLOCK 4

/* setsockopt: the options the SDK asks for do not exist here, so it only
 * reports success. */
int nonport_setsockopt(void)
{
    return RecordErrorCode(0, -1);
}

/* Address of a dotted text, -1 if it is none. */
unsigned int nonport_inet_addr(const char *text)
{
    unsigned int address;

    if (SOC_InetAtoN(text, &address) == 0)
        return -1;
    return address;
}

/* Error of the last socket call that failed. */
int GOAGetLastError(void)
{
    return gNonport.lastError;
}

/* Makes the calls on a socket wait or not; returns 1 on success. */
int SetSockBlocking(int socket, int isBlocking)
{
    int flags = SOC_Fcntl(socket, SOC_F_GETFL, 0);

    if (isBlocking != 0)
        flags = flags & ~SOC_O_NONBLOCK;
    else
        flags = flags | SOC_O_NONBLOCK;
    if (SOC_Fcntl(socket, SOC_F_SETFL, flags) == 0)
        return 1;
    return 0;
}

/* The SDK's critical sections are OSMutexes. */
void gsiInitializeCriticalSection(void *lock)
{
    OS_InitMutex(lock);
}

void gsiEnterCriticalSection(void *lock)
{
    OS_LockMutex(lock);
}

void gsiLeaveCriticalSection(void *lock)
{
    OS_UnlockMutex(lock);
}

/* Throws away a host name lookup. */
void gsiCancelResolvingHostname(GSResolveHandle *handle)
{
    gsifree(handle);
}

void gsPlatformUtil_msleep(int milliseconds)
{
    OS_Sleep(milliseconds);
}

/* Seeds the SDK's random generator with 31 bits, never with 0. */
void Util_RandSeed(int seed)
{
    unsigned int value;

    if (seed != 0)
        value = seed & ~0x80000000;
    else
        value = 1;
    gNonportRandom = value;
}
