/* CPS: start of the TCP/IP stack. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CPS_Startup main_0207b06c_usa_Function
#define gCpsWork target_021cdb44
#define empty_func target_0207b060
#define gCpsTcpipThread target_021cddac
#define gCpsScavengerThread target_021cdcec
#define gCpsThreadPriority target_020c7960
#define OS_CreateThread target_02093140
#define OS_WakeupThreadDirect target_020934dc
#define gCpsMyMac target_021ce02c
#define gCpsTcpipStackEnd target_021cf380
#define gCpsScavengerStackEnd target_021ceb80
#define default_link_is_on target_0207b064
#define cps_tcpip target_0207dddc
#define network_scavenger target_0207ea40
#define KeepVersionText target_02000b98
#define OS_GetTick target_02094654
#define OS_GetMacAddress target_02094c8c
/* NAMES END */
#include "wwdiy/net_stack.h"

typedef unsigned long long u64;

extern "C" CpsWork gCpsWork;
extern "C" u8 gCpsMyMac[], gCpsTcpipThread[], gCpsScavengerThread[];
extern "C" u8 gCpsTcpipStackEnd[], gCpsScavengerStackEnd[];
extern "C" u32 gCpsThreadPriority;
extern "C" void target_02000be8(void); /* version text of the library */
extern "C" void empty_func(void);
extern "C" void default_link_is_on(void);
extern "C" void cps_tcpip(void);
extern "C" void network_scavenger(void);
extern "C" void KeepVersionText(void *);
extern "C" u64 OS_GetTick(void);
extern "C" void OS_GetMacAddress(void *);
extern "C" void OS_CreateThread(void *, void *, int, void *, int, u32);
extern "C" void OS_WakeupThreadDirect(void *);

#define CPS_STACK_SIZE 0x800
#define MAKE_U64(high, low) ((u64)(high) << 32 | (low))

/* Copies the configuration, seeds the random numbers (from the clock unless
 * a seed is given), draws the first local port, and starts the threads that
 * take packets in and that look after timeouts. Draft: not retail's code. */
extern "C" void CPS_Startup(CpsConfig *config)
{
    u64 seed;
    u64 random;

    KeepVersionText((void *)target_02000be8);
    seed = ((u64)config->randomSeedHigh << 32) | config->randomSeedLow;
    if (seed == 0)
        seed = OS_GetTick();
    gCpsWork.randomState[0] = (u32)seed;
    gCpsWork.randomState[1] = (u32)(seed >> 32);
    gCpsWork.randomFactor[0] = 0x6c078965;
    gCpsWork.randomFactor[1] = 0x5d588b65;
    gCpsWork.randomAdd[0] = 0x269ec3;
    gCpsWork.randomAdd[1] = 0;
    if (config->alloc != 0 && config->free != 0) {
        gCpsWork.alloc = config->alloc;
        gCpsWork.free = config->free;
    } else {
        gCpsWork.alloc = (u32)empty_func;
        gCpsWork.free = (u32)empty_func;
    }
    gCpsWork.mode = config->mode;
    gCpsWork.maxSegmentSize = (u16)(config->maxSegmentSize ? config->maxSegmentSize : CPS_DEFAULT_SEGMENT_SIZE);
    gCpsWork.requestedIp = config->requestedIp;
    gCpsWork.yieldWait = config->yieldWait;
    gCpsWork.dhcpCallback = config->dhcpCallback ? config->dhcpCallback : (u32)empty_func;
    gCpsWork.linkIsOn = config->linkIsOn ? config->linkIsOn : (u32)default_link_is_on;
    gCpsWork.lanBuffer = config->lanBuffer;
    gCpsWork.lanBufferLength = config->lanBufferLength;
    gCpsWork.unknown30 = 0;
    gCpsWork.unknown28 = 0;
    random = MAKE_U64(gCpsWork.randomState[1], gCpsWork.randomState[0]) *
                 MAKE_U64(gCpsWork.randomFactor[1], gCpsWork.randomFactor[0]) +
             MAKE_U64(gCpsWork.randomAdd[1], gCpsWork.randomAdd[0]);
    gCpsWork.randomState[0] = (u32)random;
    gCpsWork.randomState[1] = (u32)(random >> 32);
    gCpsWork.nextLocalPort = (u16)((u32)(((random >> 32) * 0xf88) >> 32) + 0x400);
    OS_GetMacAddress(gCpsMyMac);
    gCpsWork.unknown01 = 0;
    OS_CreateThread(gCpsTcpipThread, (void *)cps_tcpip, 0, gCpsTcpipStackEnd, CPS_STACK_SIZE, gCpsThreadPriority);
    OS_CreateThread(gCpsScavengerThread, (void *)network_scavenger, 0, gCpsScavengerStackEnd, CPS_STACK_SIZE,
                    gCpsThreadPriority);
    OS_WakeupThreadDirect(gCpsTcpipThread);
    OS_WakeupThreadDirect(gCpsScavengerThread);
}
