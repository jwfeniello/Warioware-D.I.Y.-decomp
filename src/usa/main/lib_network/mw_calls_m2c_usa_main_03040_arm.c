/* SOCL: closing sockets, the lists of sockets, addresses; SOC wrappers. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SOCLi_ShutdownCallBack main_02079cb8_usa_m2c
#define SOCLi_SocketRegister main_0207a4e4_usa_m2c
#define SOCLi_SocketUnregister main_0207a524_usa_m2c
#define SOCLi_SocketRegisterTrash main_0207a50c_usa_m2c
#define SOC_Connect main_0207a64c_usa_m2c
#define SOCL_SetResolver main_0207a324_usa_m2c
#define SOCL_InetAtoH main_0207a2d8_usa_m2c
#define SOCL_IsClosed main_02079ce8_usa_m2c
#define SOCL_GetHostID main_0207a358_usa_m2c
#define SOC_Bind main_0207a620_usa_m2c
#define SOCLi_CloseCallBack main_02079dec_usa_m2c
#define SOCL_CalmDown main_0207a1ac_usa_m2c
#define SOCLi_SocketUnregisterTrash main_0207a584_usa_m2c
#define SOCLi_MemCpy main_02079b74_usa_m2c
#define gCpsDnsIp target_021cdba4
#define gSoclUdpSendSocket target_021cd950
#define gCpsMyIp target_021cdb94
#define SOCLi_SocketRegisterList target_0207a4fc
#define SOCLi_SocketUnregisterList target_0207a53c
#define CPS_TcpShutdown target_0207e1bc
#define OS_DisableInterrupts target_02094b6c
#define OS_RestoreInterrupts target_02094b80
#define MI_CpuCopy8 target_020956d8
#define gSoclHostIp target_021cd948
#define gSoclSocketList target_021cd9b0
#define gSoclSocketTrash target_021cd9b4
#define SOCLi_SendCommandPacket target_020785c4
#define SOCL_Bind target_02078ad8
#define SOCL_Connect target_02078b48
#define SOCL_Close target_02079d1c
#define SOCLi_TrashSocket target_0207a024
#define CPS_SocUnRegister target_0207df4c
#define CPS_SocRelease target_0207e024
#define CPS_TcpClose target_0207e1f8
#define WCM_SetRecvDCFCallback target_02087264
#define OS_JoinThread target_020933e0
#define OS_Sleep target_020936b0
#define SOCL_CloseAll target_0207a104
#define gSoclDhcpState target_021cd94c
#define SOCL_SocketIsInvalid target_0207a59c
#define SOCL_SocketIsInTrash target_0207a5d0
#define CPS_CalmDown target_0207b2a8
#define CPS_Resolve target_0207fa58
#define OS_GetProcMode target_02094bd0
/* NAMES END */
#include "wwdiy/net_stack.h"

/* The build resolves calls by address, so a call to a function of this very
 * file goes through these names. */
#define CallSOCLi_SocketRegisterTrash target_0207a50c
#define CallSOCLi_SocketUnregister target_0207a524
#define CallSOCL_IsClosed target_02079ce8
#define CallSOCL_GetHostID target_0207a358

int SOCLi_SendCommandPacket();
int SOCL_Bind();
int SOCL_Connect();
int SOCL_Close();
int SOCLi_TrashSocket();
int SOCLi_SocketRegisterList();
int CallSOCLi_SocketRegisterTrash();
int CallSOCLi_SocketUnregister();
int SOCLi_SocketUnregisterList();
int CPS_SocUnRegister();
int CPS_SocRelease();
int CPS_TcpShutdown();
int CPS_TcpClose();
int WCM_SetRecvDCFCallback();
int OS_JoinThread();
int OS_Sleep();
int OS_DisableInterrupts();
int OS_RestoreInterrupts();
int MI_CpuCopy8();
extern int gCpsDnsIp[2];
extern int CallSOCL_IsClosed();
extern int SOCL_CloseAll();
extern int gSoclHostIp;
extern int gSoclDhcpState;
extern int gSoclUdpSendSocket;
extern int gCpsMyIp;
extern SoclSocket *gSoclSocketList;
extern SoclSocket *gSoclSocketTrash;
int CallSOCL_GetHostID();
int SOCL_SocketIsInvalid();
int SOCL_SocketIsInTrash();
int CPS_CalmDown();
int CPS_Resolve();
int OS_GetProcMode();

#define PROC_MODE_IRQ 0x12

/* Command: ends the sending side of a TCP or SSL socket. */
s32 SOCLi_ShutdownCallBack(SoclCommand *command) {
    int isTcp;
    s8 mode;

    isTcp = 1;
    mode = command->socket->mode;
    if ((mode != SOCL_MODE_TCP) && (mode != SOCL_MODE_SSL)) {
        isTcp = 0;
    }
    if (isTcp != 0) {
        CPS_TcpShutdown();
    }
    return 0;
}

/* The list of open sockets, and the list of closed ones that wait until
 * their threads have ended. */
void SOCLi_SocketRegister(SoclSocket *socket) {
    SOCLi_SocketRegisterList(&gSoclSocketList, socket);
}

void SOCLi_SocketUnregister(SoclSocket *socket) {
    SOCLi_SocketUnregisterList(&gSoclSocketList, socket);
}

void SOCLi_SocketRegisterTrash(SoclSocket *socket) {
    SOCLi_SocketRegisterList(&gSoclSocketTrash, socket);
}

/* Connects to an address in network byte order. */
void SOC_Connect(int socket, SocAddress *address) {
    u16 port;
    u32 ip;

    port = address->port;
    ip = address->ip;
    SOCL_Connect(socket, NET_SWAP16(port), NET_SWAP32(ip));
}

/* Sets the two DNS servers; fails while there is no address of our own. */
int SOCL_SetResolver(int dns1, int dns2) {
    if (CallSOCL_GetHostID() == 0) {
        return SOC_ERROR_NET_RESET;
    }
    gCpsDnsIp[0] = dns1;
    gCpsDnsIp[1] = dns2;
    return 0;
}

/* Address from dotted text. Without DNS servers, taken away for the moment,
 * the resolver can only read numbers. */
int SOCL_InetAtoH(char *text) {
    int ip;
    int irq;
    int dns1;
    int dns2;

    irq = OS_DisableInterrupts();
    dns1 = gCpsDnsIp[0];
    dns2 = gCpsDnsIp[1];
    gCpsDnsIp[0] = 0;
    gCpsDnsIp[1] = 0;
    ip = CPS_Resolve(text);
    gCpsDnsIp[0] = dns1;
    gCpsDnsIp[1] = dns2;
    OS_RestoreInterrupts(irq);
    return ip;
}

/* 1 if the socket was valid once and nothing of it is left. */
int SOCL_IsClosed(int socket) {
    if ((socket >= 0) && (SOCL_SocketIsInvalid() != 0) && (SOCL_SocketIsInTrash(socket) == 0)) {
        return 1;
    }
    return 0;
}

/* Our own address, 0 if there is none yet. While DHCP is at work the caller
 * sleeps 10 ms, so that polling this does not block it. */
int SOCL_GetHostID(void) {
    if (gCpsMyIp == 0) {
        if (((gSoclDhcpState & (SOCL_DHCP_STARTED | SOCL_DHCP_DONE)) == SOCL_DHCP_STARTED) &&
            (OS_GetProcMode() != PROC_MODE_IRQ)) {
            OS_Sleep(10);
        }
    } else if (gSoclHostIp == 0) {
        gSoclHostIp = gCpsMyIp;
    }
    return gCpsMyIp;
}

/* Binds to the port of an address in network byte order. */
void SOC_Bind(int socket, SocAddress *address) {
    u16 port;

    port = address->port;
    SOCL_Bind(socket, NET_SWAP16(port));
}

/* Command: closes a socket. First waits for its send thread to end, closes
 * the TCP connection, sends the pipe the NULL command that ends its own
 * thread, and moves the socket from the open ones to those waiting for
 * release. */
s32 SOCLi_CloseCallBack(SoclCommand *command) {
    int irq;
    SoclCommandPipe *pipe;
    int isTcp;
    s8 mode;
    SoclSocket *socket;

    socket = command->socket;
    isTcp = 1;
    mode = socket->mode;
    if ((mode != SOCL_MODE_TCP) && (mode != SOCL_MODE_SSL)) {
        isTcp = 0;
    }
    if (isTcp != 0) {
        OS_JoinThread(socket->sendPipe->thread);
        CPS_TcpShutdown();
        CPS_TcpClose();
        CPS_SocRelease();
    }
    CPS_SocUnRegister();
    socket->state = (s16)(socket->state & ~(SOCL_STATE_CONNECTING | SOCL_STATE_CONNECTED));
    if (socket->mode == SOCL_MODE_UDP_SEND) {
        pipe = socket->sendPipe;
    } else {
        pipe = socket->receivePipe;
    }
    SOCLi_SendCommandPacket(pipe, 0);
    irq = OS_DisableInterrupts();
    CallSOCLi_SocketUnregister(socket);
    CallSOCLi_SocketRegisterTrash(socket);
    OS_RestoreInterrupts(irq);
    socket->state = (s16)(socket->state | SOCL_STATE_WAIT_RELEASE);
    return 0;
}

/* Prepares the end of the socket layer step by step; the caller repeats it
 * while the result is "in progress": first all sockets close, the UDP send
 * socket last, then CPS stops, then no more packets are taken from WCM. */
int SOCL_CalmDown(void) {
    int result;

    if (gSoclUdpSendSocket != 0) {
        result = SOCL_CloseAll();
        if (result == 0) {
            SOCL_Close(gSoclUdpSendSocket);
            if (CallSOCL_IsClosed(gSoclUdpSendSocket) != 0) {
                gSoclUdpSendSocket = 0;
            }
            result = SOC_ERROR_IN_PROGRESS;
        }
        SOCLi_TrashSocket();
    } else if (CPS_CalmDown() == 0) {
        result = SOC_ERROR_IN_PROGRESS;
    } else {
        WCM_SetRecvDCFCallback(0);
        result = 0;
    }
    return result;
}

void SOCLi_SocketUnregisterTrash(SoclSocket *socket) {
    SOCLi_SocketUnregisterList(&gSoclSocketTrash, socket);
}

/* Copies up to `size` bytes from the two pieces of a write command and moves
 * them on past what was copied; returns the number of bytes. */
int SOCLi_MemCpy(int destination, int size, SoclWriteCommand *source) {
    int rest;
    int length1;
    int length2;

    length1 = source->length1;
    length2 = source->length2;
    if (length1 > size) {
        length1 = size;
        length2 = 0;
    } else {
        rest = size - length1;
        if (length2 > rest) {
            length2 = rest;
        }
    }
    if (length1 > 0) {
        MI_CpuCopy8(source->data1, destination, length1);
        source->data1 = source->data1 + length1;
        source->length1 = source->length1 - length1;
    }
    if (length2 > 0) {
        MI_CpuCopy8(source->data2, destination + length1, length2);
        source->data2 = source->data2 + length2;
        source->length2 = source->length2 - length2;
    }
    return length1 + length2;
}
