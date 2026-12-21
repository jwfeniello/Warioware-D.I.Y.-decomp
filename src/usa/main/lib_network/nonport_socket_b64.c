/* GameSpy common: the socket, thread, timer and number helpers every other
 * part of the SDK is built on. */
#include "wwdiy/gamespy.h"

extern GSCore gStaticCore;
extern unsigned int gNonportRandom;

extern int RecordErrorCode(int result, int error);
extern unsigned int nextlongrand(unsigned int seed);
extern void *gsimalloc(unsigned int size);
extern void gsifree(void *memory);
extern int target_0207a5f4(int family, int type, int protocol); /* SOC_Socket */
extern int target_0207a6a8(int socket, char *buffer, int length, int flags); /* SOC_Recv */
extern int target_0207a75c(int socket, const char *buffer, int length,
                           int flags); /* SOC_Send */
extern int SOC_Shutdown(int socket, int how);
extern int SOC_Close(int socket);
extern GSHostEntry *SOC_GetHostByName(const char *name);
extern int OS_DisableInterrupts_IrqAndFiq(void);
extern void OS_RestoreInterrupts_IrqAndFiq(int state);

/* The BSD socket calls on top of NitroWiFi's: a negative result is stored for
 * GOAGetLastError and becomes -1. */
int nonport_socket(int family, int type, int protocol)
{
    return RecordErrorCode(target_0207a5f4(family, type, protocol), -1);
}

int nonport_closesocket(int socket)
{
    return RecordErrorCode(SOC_Close(socket), -1);
}

int nonport_shutdown(int socket, int how)
{
    return RecordErrorCode(SOC_Shutdown(socket, how), -1);
}

int nonport_recv(int socket, char *buffer, int length, int flags)
{
    return RecordErrorCode(target_0207a6a8(socket, buffer, length, flags), -1);
}

int nonport_send(int socket, const char *buffer, int length, int flags)
{
    return RecordErrorCode(target_0207a75c(socket, buffer, length, flags), -1);
}

/* Adds one to a counter with interrupts off; returns the new value. */
int gsiInterlockedIncrement(int *counter)
{
    int value;
    int interrupts = OS_DisableInterrupts_IrqAndFiq();

    value = *counter + 1;
    *counter = value;
    OS_RestoreInterrupts_IrqAndFiq(interrupts);
    return value;
}

/* Takes one off a counter with interrupts off; returns the new value. */
int gsiInterlockedDecrement(int *counter)
{
    int value;
    int interrupts = OS_DisableInterrupts_IrqAndFiq();

    value = *counter - 1;
    *counter = value;
    OS_RestoreInterrupts_IrqAndFiq(interrupts);
    return value;
}

/* An OSMutex needs no cleanup. */
void gsiDeleteCriticalSection(void *lock)
{
}

/* Looks a host name up (the call waits for the answer) and stores the result
 * as the handle that gsiGetResolvedIP reads; -1 on failure. */
int gsiStartResolvingHostname(const char *name, GSResolveHandle **handle)
{
    GSHostEntry *host;
    GSResolveHandle *result;

    host = SOC_GetHostByName(name);
    if (host == 0)
        return -1;
    result = (GSResolveHandle *)gsimalloc(sizeof(GSResolveHandle));
    if (result == 0)
        return -1;
    result->ip = **host->addresses;
    *handle = result;
    return 0;
}

/* Returns the address of a lookup and frees its handle. */
unsigned int gsiGetResolvedIP(GSResolveHandle *handle)
{
    unsigned int ip = handle->ip;

    gsifree(handle);
    return ip;
}

/* The socket library is started by the DWC code, so these do nothing. */
void SocketStartUp(void)
{
}

void SocketShutDown(void)
{
}

/* Next number of the SDK's own random generator. */
unsigned int nonport_longrand(void)
{
    return gNonportRandom = nextlongrand(gNonportRandom);
}

typedef struct B64EncodeState {
    const char *input;
    int length;
    int encodingType;
} B64EncodeState;

/* Starts a base 64 encoding that B64EncodeStream continues. */
void B64InitEncodeStream(B64EncodeState *stream, const char *input, int length,
                         int encodingType)
{
    stream->input = input;
    stream->length = length;
    stream->encodingType = encodingType;
}

/* Default handler of a failed assertion; this build ignores them. */
void _gsDebugAssert(const char *message)
{
}

GSCore *gsiGetStaticCore(void)
{
    return &gStaticCore;
}

/* Drops the zero words at the top of a big number. */
int gsiLargeIntStripLeadingZeroes(GSLargeInt *number)
{
    while (number->length != 0 && number->data[number->length - 1] == 0)
        --number->length;
    return 1;
}
