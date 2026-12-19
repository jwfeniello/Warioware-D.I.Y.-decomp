/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_CleanupInet ov030_02216230_usa_m2c_verified_sweep_sp2p4_natural
#define gInet target_02252850
#define DWC_AC_Destroy target_0220c66c
#define DWCi_WdsScan_Stop target_0220fc58
#define DWC_AC_CleanupGetWDSInfo target_0220fc74
#define OS_Sleep target_020936b0
#define DWC_AC_ProcessGetWDSInfo target_0220f920
/* NAMES END */
#include "wwdiy/dwc_core.h"

void DWCi_WdsScan_Stop();
void DWC_AC_CleanupGetWDSInfo();
extern InetState gInet;
extern s32 OS_Sleep();
extern s32 DWC_AC_Destroy();
u32 DWC_AC_ProcessGetWDSInfo();

/* Ends the connection and frees its memory, waiting until that is done. */
s32 DWC_CleanupInet(void) {
    if (gInet.control == NULL) {
        return (s32) &gInet;
    }
    if (gInet.control->state == INET_STATE_IDLE) {
        if (gInet.control->hotspotSearch == INET_HOTSPOT_SEARCHING) {
            DWCi_WdsScan_Stop();
            do {
            } while ((u32) (DWC_AC_ProcessGetWDSInfo() - 2) > 2U);
            DWC_AC_CleanupGetWDSInfo();
        }
        gInet.control = NULL;
        return (s32) &gInet;
    }
    if (DWC_AC_Destroy() == 0) {
        do {
            OS_Sleep(0xAU);
        } while (DWC_AC_Destroy() == 0);
    }
    gInet.control = NULL;
    return (s32) &gInet;
}
