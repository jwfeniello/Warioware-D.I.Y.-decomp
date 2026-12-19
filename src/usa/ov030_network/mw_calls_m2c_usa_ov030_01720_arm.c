/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_Ndi_unprepareHttpCallback ov030_0224a668_usa_m2c
#define DWCi_Ndi_kickThread ov030_0224a694_usa_m2c
#define nd_runHttp ov030_02249d3c_usa_m2c
#define DWCi_Ndi_getUserAgent ov030_02249614_usa_m2c
#define DWCi_Ndi_lockGlobal ov030_0224a5cc_usa_m2c
#define DWCi_NdGetProgress ov030_0224a2a0_usa_m2c
#define DWCi_Ndi_prepareHttpCallback ov030_0224a620_usa_m2c
#define DWCi_Ndi_unlockGlobal ov030_0224a5e0_usa_m2c
#define DWCi_Ndi_strlen ov030_0224a708_usa_m2c
#define DWCi_Ndi_memclr ov030_0224a720_usa_m2c
#define DWCi_Ndi_strncmp ov030_0224a714_usa_m2c
#define DWCi_Ndi_strToInt ov030_0224a74c_usa_m2c
#define DWCi_Ndi_intToStr ov030_0224a758_usa_m2c
#define DWC_GdbGetState ov030_0224aa14_usa_m2c
#define DWC_GdbShutdown ov030_0224a99c_usa_m2c
#define DWC_GdbGetAsyncResult ov030_0224aa34_usa_m2c
#define gGdb target_022568b0
#define gNdHttpMutex target_02256880
#define OS_LockMutex target_02093be4
#define gNdHttpBusy target_0225687c
#define OS_UnlockMutex target_02093c68
#define gNdMutex target_02256898
#define DWC_ShutdownGHTTP target_02222774
#define OS_SendMessage target_0209397c
#define NHTTP_SendRequestAsync target_02246b44
#define gNdRequestId target_022566b8
#define nd_freeHttp target_02249968
#define gNdError target_022566b0
#define OS_SNPrintf target_02092cfc
#define str_Nitro_WiFi_SDK_d_d_022520f0 target_022520f0
#define NHTTP_GetProgress target_022472b8
#define STD_GetStringLength target_020a6724
#define MI_CpuFill8 target_0209561c
#define STD_CompareNString target_020a6778
#define NHTTPi_strToInt target_02248ab4
#define NHTTPi_intToStr target_02248b4c
#define DWCi_IsError target_02215b50
#define DWCi_GdbPrintf target_0224b108
#define str_not_initialized target_02252310
#define sakeShutdown target_02076534
#define DWCi_GdbShutdownGsCore target_0224b220
/* NAMES END */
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
