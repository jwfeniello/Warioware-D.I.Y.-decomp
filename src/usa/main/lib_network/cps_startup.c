/* CPS: start of the TCP/IP stack. */
#include "wwdiy/net_stack.h"

typedef unsigned long long u64;

extern CpsWork gCpsWork;
extern u8 gCpsMyMac[], gCpsTcpipThread[], gCpsScavengerThread[];
extern u8 gCpsTcpipStackEnd[], gCpsScavengerStackEnd[];
extern u32 gCpsThreadPriority;
void target_02000be8(void); /* version text of the library */
void empty_func(void);
void default_link_is_on(void);
void cps_tcpip(void);
void network_scavenger(void);
void KeepVersionText(void *);
u64 OS_GetTick(void);
void OS_GetMacAddress(void *);
void OS_CreateThread(void *, void *, int, void *, int, u32);
void OS_WakeupThreadDirect(void *);

#define CPS_STACK_SIZE 0x800
#define FIRST_LOCAL_PORT 1024
#define LAST_LOCAL_PORT 5000

/* The C library's random numbers (MATHRandContext32 of NitroSDK). */
typedef struct RandomContext {
    u64 state;
    u64 factor;
    u64 add;
} RandomContext;

static inline void InitRandom(RandomContext *random, u64 seed)
{
    random->state = seed;
    random->factor = (1566083941LL << 32) + 1812433253LL;
    random->add = 2531011;
}

/* A random number below `max`, or any if `max` is 0. */
static inline u32 Random(RandomContext *random, u32 max)
{
    random->state = random->factor * random->state + random->add;
    if (max == 0)
        return (u32)(random->state >> 32);
    else
        return (u32)(((random->state >> 32) * max) >> 32);
}

#define RANDOM_SEED(config) (*(u64 *)&(config)->randomSeedLow)
#define RANDOM_CONTEXT ((RandomContext *)gCpsWork.randomState)

/* Copies the configuration, seeds the random numbers (from the clock unless
 * a seed is given), draws the first local port, and starts the threads that
 * take packets in and that look after timeouts. Built, like the rest of CPS
 * probably, with an earlier release of the compiler (2.0/sp1p2). */
void CPS_Startup(CpsConfig *config)
{
    KeepVersionText((void *)target_02000be8);
    if (RANDOM_SEED(config) != 0)
        InitRandom(RANDOM_CONTEXT, RANDOM_SEED(config));
    else
        InitRandom(RANDOM_CONTEXT, OS_GetTick());
    if (config->alloc != 0 && config->free != 0) {
        gCpsWork.alloc = config->alloc;
        gCpsWork.free = config->free;
    } else {
        gCpsWork.alloc = (u32)empty_func;
        gCpsWork.free = (u32)empty_func;
    }
    gCpsWork.mode = config->mode;
    if (config->maxSegmentSize != 0)
        gCpsWork.maxSegmentSize = config->maxSegmentSize;
    else
        gCpsWork.maxSegmentSize = CPS_DEFAULT_SEGMENT_SIZE;
    gCpsWork.requestedIp = config->requestedIp;
    gCpsWork.yieldWait = config->yieldWait;
    if (config->dhcpCallback)
        gCpsWork.dhcpCallback = config->dhcpCallback;
    else
        gCpsWork.dhcpCallback = (u32)empty_func;
    if (config->linkIsOn)
        gCpsWork.linkIsOn = config->linkIsOn;
    else
        gCpsWork.linkIsOn = (u32)default_link_is_on;
    gCpsWork.lanBuffer = config->lanBuffer;
    gCpsWork.lanBufferLength = config->lanBufferLength;
    gCpsWork.lanReadPosition = 0;
    gCpsWork.lanWritePosition = 0;
    gCpsWork.nextLocalPort =
        FIRST_LOCAL_PORT + Random(RANDOM_CONTEXT, LAST_LOCAL_PORT - FIRST_LOCAL_PORT);
    OS_GetMacAddress(gCpsMyMac);
    gCpsWork.ipCollision = 0;
    OS_CreateThread(gCpsTcpipThread, (void *)cps_tcpip, 0, gCpsTcpipStackEnd, CPS_STACK_SIZE,
                    gCpsThreadPriority);
    OS_CreateThread(gCpsScavengerThread, (void *)network_scavenger, 0, gCpsScavengerStackEnd,
                    CPS_STACK_SIZE, gCpsThreadPriority);
    OS_WakeupThreadDirect(gCpsTcpipThread);
    OS_WakeupThreadDirect(gCpsScavengerThread);
}
