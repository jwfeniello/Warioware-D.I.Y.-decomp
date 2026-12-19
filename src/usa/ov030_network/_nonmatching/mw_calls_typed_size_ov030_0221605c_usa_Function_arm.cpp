/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_GetInetStatus ov030_0221605c_usa_Function
#define gInet target_02252850
#define DWCi_SetError target_02215b6c
#define DWC_ProcessInet target_02215f40
#define DWC_AC_GetStatus target_0220c578
#define CPS_GetSslHandshakePriority target_0207fe50
#define DWC_CleanupInet target_02216230
#define DWC_InitInetEx target_02215d24
#define DWC_AC_StartupGetWDSInfo target_0220f8b0
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern "C" {
extern InetState gInet;
void DWC_ProcessInet(void);
void DWCi_SetError(s32 error, s32 code);
s32 DWC_AC_GetStatus(void);
s32 CPS_GetSslHandshakePriority(void);
void DWC_CleanupInet(void);
void DWC_InitInetEx(InetControl *control, u32 dmaNo, s32 powerMode, u32 sslPriority);
void DWC_AC_StartupGetWDSInfo(WdsFoundAp *out, s32 dmaNo);
}

/* The state of the connection, INET_STATE_*. When auto-connect fails for
 * the first time, the beacons are searched for a Nintendo hotspot; if that
 * does not help either, the lower of the two error codes is reported. */
extern "C" s32 DWC_GetInetStatus(void)
{
    InetControl *control = gInet.control;
    s32 status;

    if (control == 0) {
        return INET_STATE_NONE;
    }
    switch (control->hotspotSearch) {
    case INET_HOTSPOT_SEARCHING:
        return INET_STATE_OPERATING;
    case INET_HOTSPOT_FOUND:
        return INET_STATE_OPERATING;
    case INET_HOTSPOT_FAILED:
        DWC_ProcessInet();
        DWCi_SetError(DWC_ERROR_AC_ANY, gInet.firstError);
        gInet.control->state = INET_STATE_ERROR;
        gInet.control->hotspotSearch = INET_HOTSPOT_ENDED;
        return INET_STATE_ERROR;
    case INET_HOTSPOT_ENDED:
        return INET_STATE_ERROR;
    case INET_HOTSPOT_STOPPING:
        return INET_STATE_DISCONNECTING;
    }
    if (control->state == INET_STATE_IDLE) {
        return INET_STATE_IDLE;
    }
    status = DWC_AC_GetStatus();
    if (status == 5) {
        gInet.control->state = INET_STATE_CONNECTED;
        gInet.control->online = 1;
        gInet.control->hotspotTried = 1;
        return INET_STATE_CONNECTED;
    }
    if (status >= 0) {
        return INET_STATE_OPERATING;
    }
    if (status >= -10) {
        gInet.control->hotspotTried = 1;
        DWCi_SetError(DWC_ERROR_FATAL, -50199);
        gInet.control->state = INET_STATE_FATAL_ERROR;
        return INET_STATE_FATAL_ERROR;
    }
    control = gInet.control;
    if (control->hotspotTried == 0) {
        u32 dmaNo = control->dmaNo;
        s32 sslPriority = CPS_GetSslHandshakePriority();

        gInet.firstError = status;
        DWC_CleanupInet();
        DWC_InitInetEx(control, dmaNo, 1, (u16)sslPriority);
        DWC_AC_StartupGetWDSInfo(&gInet.control->hotspot, 1);
        gInet.control->hotspotSearch = INET_HOTSPOT_SEARCHING;
        gInet.control->acResult = 0;
        return INET_STATE_OPERATING;
    }
    if (gInet.firstError < status) {
        status = gInet.firstError;
    }
    DWCi_SetError(DWC_ERROR_AC_ANY, status);
    gInet.control->state = INET_STATE_ERROR;
    return INET_STATE_ERROR;
}
