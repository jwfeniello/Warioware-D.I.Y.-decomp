#include "wwdiy/dwc_move.h"

/* The retail copies of functions of this file: calls have to name them by address. */
#define DWCi_Ndi_lockGlobal_ target_0224a5cc
#define DWCi_Ndi_unlockGlobal_ target_0224a5e0
void DWCi_Ndi_lockGlobal_(void);
void DWCi_Ndi_unlockGlobal_(void);

/* The HTTP client has room for a new request again. */
void DWCi_Ndi_unprepareHttpCallback(void)
{
    OS_LockMutex(gNdHttpMutex);
    gNdHttpBusy = 0;
    OS_UnlockMutex(gNdHttpMutex);
}

/* Wakes a thread that waits for the end of a download. */
void DWCi_Ndi_kickThread(void *queue)
{
    OS_SendMessage(queue, 0, 0);
}

/* Sends a request. Returns 0 (and frees it) when that fails. */
int nd_runHttp(NdRequest *request, HttpRequest *http)
{
    int id;

    DWCi_Ndi_lockGlobal_();
    id = NHTTP_SendRequestAsync(http);
    request->id = id;
    gNdRequestId = id;
    DWCi_Ndi_unlockGlobal_();
    if (request->id >= 0) {
        return 1;
    }
    nd_freeHttp(request, http);
    gNdError = ND_ERROR_HTTP;
    return 0;
}

void DWCi_Ndi_getUserAgent(char *dest)
{
    OS_SNPrintf(dest, 33, str_Nitro_WiFi_SDK_d_d_022520f0, 3, 1);
}

void DWCi_Ndi_lockGlobal(void)
{
    OS_LockMutex(gNdMutex);
}

/* The bytes of the running download: received, and in all. */
void DWCi_NdGetProgress(u32 *received, u32 *total)
{
    NHTTP_GetProgress(received, total);
}

/* Reserves the HTTP client for a request. Returns 0 while one is running. */
int DWCi_Ndi_prepareHttpCallback(void)
{
    int isFree;

    OS_LockMutex(gNdHttpMutex);
    if (gNdHttpBusy == 0) {
        isFree = 1;
    } else {
        isFree = 0;
    }
    if (isFree != 0) {
        gNdHttpBusy = 1;
    }
    OS_UnlockMutex(gNdHttpMutex);
    return isFree;
}

void DWCi_Ndi_unlockGlobal(void)
{
    OS_UnlockMutex(gNdMutex);
}

int DWCi_Ndi_strlen(const char *text)
{
    return STD_GetStringLength(text);
}

void DWCi_Ndi_memclr(void *dest, int size)
{
    MI_CpuFill8(dest, 0, size);
}

int DWCi_Ndi_strncmp(const char *left, const char *right, int count)
{
    return STD_CompareNString(left, right, count);
}

int DWCi_Ndi_strToInt(const char *text, int length)
{
    return NHTTPi_strToInt(text, length);
}

int DWCi_Ndi_intToStr(char *dest, u32 value)
{
    return NHTTPi_intToStr(dest, value);
}

/* enum GdbStateId */
int DWC_GdbGetState(void)
{
    if (DWCi_IsError() != 0) {
        return GDB_STATE_DWC_ERROR;
    }
    return gGdb.state;
}

extern void DWC_ShutdownGHTTP(void); /* ends the GameSpy HTTP requests */

/* Ends the game database client. */
int DWC_GdbShutdown(void)
{
    if (gGdb.state == GDB_STATE_NOT_INITIALIZED) {
        DWCi_GdbPrintf(267, str_not_initialized);
        return GDB_ERROR_NOT_INITIALIZED;
    }
    gGdb.state = GDB_STATE_NOT_INITIALIZED;
    DWC_ShutdownGHTTP();
    sakeShutdown(gGdb.sake);
    DWCi_GdbShutdownGsCore();
    return GDB_ERROR_NONE;
}

/* How the last request ended: enum GdbAsyncResult. */
int DWC_GdbGetAsyncResult(void)
{
    return gGdb.result;
}
