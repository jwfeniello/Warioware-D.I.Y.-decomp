#include "wwdiy/dwc_core.h"

extern char str_FREE_DWCauth[];
extern DwcAuth gDwcAuth;
extern WdsWork *gWdsWork;
extern s32 MI_CpuFill8();
extern s32 WM_InitializeForListening();
extern s32 MATHi_CRC16InitTableRev();
extern s32 DWC_Http_Destroy();
u32 WDS_GetWorkAreaSize();

/* Starts the wireless hardware for listening to beacons; -1 without a
 * callback, 0 when it was begun, else WM's error. */
s32 WDS_Initialize(WdsWork *work, void *callback, u16 dmaNo, s32 unused) {
    s32 result;

    if (callback == NULL) {
        return -1;
    }
    gWdsWork = work;
    MI_CpuFill8((u32) gWdsWork, 0, WDS_GetWorkAreaSize());
    gWdsWork->state = 0;
    gWdsWork->crc = 0;
    MATHi_CRC16InitTableRev(gWdsWork->crcTable, 0xA001U);
    result = WM_InitializeForListening(gWdsWork, callback, dmaNo, unused);
    if (result == 2) {
        result = 0;
    }
    return result;
}

/* Frees the authentication's work and its HTTP request. */
s32 DWC_Auth_Destroy(void) {
    DwcFree release;
    HttpWork *http;

    if (gDwcAuth.work == NULL) {
        return (s32) gDwcAuth.work;
    }
    http = gDwcAuth.work->http;
    release = gDwcAuth.work->param.release;
    if (http != NULL) {
        DWC_Http_Destroy(http);
    }
    release(str_FREE_DWCauth, gDwcAuth.work, 0);
    gDwcAuth.work = NULL;
    return (s32) &gDwcAuth;
}
