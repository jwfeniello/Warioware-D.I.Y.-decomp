/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NHTTPi_getReqFromReqQueue ov030_02245f3c_usa_m2c
#define NHTTPi_unlockReqList ov030_02245f80_usa_m2c
#define NHTTPi_kickCommThread ov030_02246050_usa_m2c
#define NHTTPi_createCommThread ov030_02245f94_usa_m2c
#define NHTTPi_lockReqList ov030_02245f6c_usa_m2c
#define NHTTPi_idleCommThread ov030_02246034_usa_m2c
#define NHTTPi_isRecvBufFull ov030_02246440_usa_m2c
#define NHTTPi_SocOpen ov030_02247010_usa_m2c
#define gNhttpMessageQueue target_0225614c
#define gNhttpMutex target_02256134
#define gNhttpThread target_0225616c
#define SOC_Socket target_0207a5f4
#define NHTTPi_getHdrFromList target_02245b94
#define gNhttpQueue target_0225586c
#define OS_UnlockMutex target_02093c68
#define OS_SendMessage target_0209397c
#define OS_IsThreadAvailable target_02093130
#define OS_InitMessageQueue target_02093954
#define gNhttpMessageBuffer target_02256130
#define OS_CreateThread target_02093140
#define NHTTPi_CommThreadProc target_022475d4
#define OS_WakeupThreadDirect target_020934dc
#define OS_LockMutex target_02093be4
#define OS_ReceiveMessage target_02093a10
#define NHTTPi_SetSSLseed target_02246ff0
#define NHTTPi_CpsAuthCallback target_02246fe4
#define SOCL_EnableSsl target_0207ae14
#define SOC_Close target_0207a810
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* Takes the oldest waiting request. (A queued request and a header field both
 * start with their links, so one function takes from either ring.) */
HttpQueued *NHTTPi_getReqFromReqQueue(void)
{
    return NHTTPi_getHdrFromList(&gNhttpQueue);
}

void NHTTPi_unlockReqList(void)
{
    OS_UnlockMutex(gNhttpMutex);
}

/* Wakes the thread: there is a request, or it is to end. */
void NHTTPi_kickCommThread(void)
{
    OS_SendMessage(gNhttpMessageQueue, 0, 0);
}

/* Starts the thread that runs the requests, on the 8 KB at `stack`. */
int NHTTPi_createCommThread(int priority, void *stack)
{
    if (OS_IsThreadAvailable() == 0) {
        return 0;
    }
    OS_InitMessageQueue(gNhttpMessageQueue, gNhttpMessageBuffer, 1);
    OS_CreateThread(gNhttpThread, NHTTPi_CommThreadProc, 0, (u8 *)stack + 0x2000, 0x2000, priority);
    OS_WakeupThreadDirect(gNhttpThread);
    return 1;
}

void NHTTPi_lockReqList(void)
{
    OS_LockMutex(gNhttpMutex);
}

/* The thread waits here until NHTTPi_kickCommThread. */
void NHTTPi_idleCommThread(void)
{
    int message;

    OS_ReceiveMessage(gNhttpMessageQueue, &message, 1);
}

int NHTTPi_isRecvBufFull(HttpResponse *response, u32 position)
{
    if ((u32)response->bufferSize <= position) {
        return 1;
    }
    return 0;
}

extern int SOC_Socket(int family, int type, int protocol); /* opens a socket */

/* Opens a socket for a request, with SSL for https. Returns it, or a value
 * below 0. */
int NHTTPi_SocOpen(HttpRequest *request)
{
    int socket;

    socket = SOC_Socket(2, 1, 0);
    if (socket >= 0 && request->https != 0) {
        NHTTPi_SetSSLseed();
        request->ssl->rootCa = request->rootCa;
        request->ssl->rootCaCount = request->rootCaCount;
        request->ssl->authCallback = NHTTPi_CpsAuthCallback;
        if (SOCL_EnableSsl(socket, request->ssl) < 0) {
            SOC_Close(socket);
            socket = -1;
        }
    }
    return socket;
}
