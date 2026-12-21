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
