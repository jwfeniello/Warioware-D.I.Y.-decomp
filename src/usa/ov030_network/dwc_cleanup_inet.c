#include "wwdiy/dwc_core.h"
#include "wwdiy/decls/main_lib_nitro.h"
#include "wwdiy/decls/ov030_network.h"

void DWCi_WdsScan_Stop();
void DWC_AC_CleanupGetWDSInfo();
extern InetState gInet;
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
