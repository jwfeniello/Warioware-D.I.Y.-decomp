/* SOC: the socket API of the Wi-Fi library; CPS: checks of addresses. */
#include "wwdiy/net_stack.h"

/* The build resolves calls by address, so a call to a function of this very
 * file goes through these names. */
#define Callip_islocal target_0207b4c4

int SOCL_Startup();
int SOCL_Shutdown();
int SOCL_Close();
int SOCL_Cleanup();
int SOCL_SetResolver();
int OS_YieldThread();
int OS_SetThreadPriority();
int OS_Sleep();
int MI_CpuCopy8();
extern u8 gLlcSnapHeader[];
extern SocWork gSocWork;
extern SoclConfig gSoclConfig;
extern u8 gCpsScavengerThread[];
extern u8 gCpsTcpipThread[];
extern int Callip_islocal();
extern int gCpsThreadPriority;
extern CpsWork gCpsWork;
void *AllocFunc_SOCL();
int WCM_SendDCFDataEx();
u32 SOCL_GetHostID();
void FreeFunc_SOCL();

/* Some of these only pass their arguments on to the layer below, which the
 * code does not show. */
void SOC_Shutdown(void) {
    SOCL_Shutdown();
}

/* Function the scavenger thread calls each round. */
void CPS_SetScavengerCallback(void *callback) {
    gCpsWork.scavengerCallback = callback;
}

/* Hands a packet to WCM. The LLC/SNAP header takes the place of the last 6
 * bytes of the MAC addresses in front of the packet. */
void send_packet(u8 *header, int headerLength, u8 *body, int bodyLength) {
    s8 failed;

    MI_CpuCopy8(gLlcSnapHeader, header + 6, 6);
    if (WCM_SendDCFDataEx(header, header + 6, headerLength - 6, body, bodyLength) < 0) {
        failed = 1;
    } else {
        failed = 0;
    }
    gCpsWork.sendFailed = failed;
}

/* Sets the two DNS servers, given in network byte order. */
void SOC_SetResolver(u32 *dns1, u32 *dns2) {
    u32 ip2;
    u32 ip1;

    ip2 = *dns2;
    ip1 = *dns1;
    SOCL_SetResolver(NET_SWAP32(ip1), NET_SWAP32(ip2));
}

/* Lets other threads run for a moment. */
void yield_thread(void) {
    if (gCpsWork.yieldWait == 0) {
        OS_YieldThread();
        return;
    }
    OS_Sleep();
}

void SOC_Cleanup(void) {
    SOCL_Cleanup();
}

/* 1 if the address needs no gateway: broadcast, ourselves, or in our own
 * network. */
int ip_islocal(int ip) {
    int isLocal;

    isLocal = 1;
    if ((ip != BROADCAST_IP) && (ip != LOOPBACK_IP)) {
        if ((ip & gCpsWork.netMask) != (gCpsWork.myIp & gCpsWork.netMask)) {
            isLocal = 0;
        }
    }
    return isLocal;
}

/* Turns the user's configuration into the one of SOCL and starts it. */
void SOC_Startup(SocConfig *config) {
    int useDhcp;
    u32 netMask;
    u32 gatewayIp;
    u32 dnsIp1;
    u32 hostIp;
    u32 dnsIp2;

    if (config->flag == 1) {
        useDhcp = 1;
    } else {
        useDhcp = 0;
    }
    gSocWork.config.useDhcp = useDhcp;
    hostIp = config->hostIp;
    gSocWork.config.hostIp = NET_SWAP32(hostIp);
    netMask = config->netMask;
    gSocWork.config.netMask = NET_SWAP32(netMask);
    gatewayIp = config->gatewayIp;
    gSocWork.config.gatewayIp = NET_SWAP32(gatewayIp);
    dnsIp1 = config->dnsIp1;
    gSocWork.config.dnsIp[0] = NET_SWAP32(dnsIp1);
    dnsIp2 = config->dnsIp2;
    gSocWork.config.dnsIp[1] = NET_SWAP32(dnsIp2);
    gSocWork.config.alloc = AllocFunc_SOCL;
    gSocWork.config.free = FreeFunc_SOCL;
    gSocWork.userAlloc = config->alloc;
    gSocWork.userFree = config->free;
    gSocWork.config.commandPacketCount = 64;
    gSocWork.config.maxSegmentSize = config->maxSegmentSize;
    gSocWork.config.receiveWindow = config->receiveWindow;
    SOCL_Startup(&gSoclConfig);
}

/* 1 for 224.0.0.0 to 239.255.255.255. */
int is_multicast(int ip) {
    if ((ip & 0xF0000000) == 0xE0000000) {
        return 1;
    }
    return 0;
}

/* Priority of the two threads of CPS. */
void CPS_SetThreadPriority(int priority) {
    gCpsThreadPriority = priority;
    OS_SetThreadPriority(gCpsTcpipThread, priority);
    OS_SetThreadPriority(gCpsScavengerThread, priority);
}

/* Where a packet for `ip` goes first: there, or to the gateway. */
int get_targetip(int ip) {
    int target;

    target = ip;
    if (Callip_islocal() == 0) {
        target = gCpsWork.gatewayIp;
    }
    return target;
}

void SOC_Close(void) {
    SOCL_Close();
}

/* Our own address in network byte order, 0 if there is none. */
u32 SOC_GetHostID(void) {
    u32 ip;

    ip = SOCL_GetHostID();
    return NET_SWAP32(ip);
}

/* 1 for the address that reaches everyone in our own network. */
int is_broadcast(int ip) {
    int hostBits;
    int isBroadcast;

    isBroadcast = 0;
    if (Callip_islocal() != 0) {
        hostBits = ~gCpsWork.netMask;
        if (hostBits == (hostBits & ip)) {
            isBroadcast = 1;
        }
    }
    return isBroadcast;
}
