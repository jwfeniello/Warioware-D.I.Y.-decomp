/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WDS_Initialize ov030_0220f598_usa_m2c_verified_sweep_sp2p4_natural
#define DWC_Auth_Destroy ov030_0220ffec_usa_m2c_verified_sweep_sp2p4_natural
#define gDwcAuth target_02252744
#define gWdsWork target_02252734
#define str_FREE_DWCauth target_0224f2ac
#define MI_CpuFill8 target_0209561c
#define WM_InitializeForListening target_0209efa0
#define MATHi_CRC16InitTableRev target_020a6238
#define DWC_Http_Destroy target_02211974
#define WDS_GetWorkAreaSize target_0220f58c
/* NAMES END */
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
