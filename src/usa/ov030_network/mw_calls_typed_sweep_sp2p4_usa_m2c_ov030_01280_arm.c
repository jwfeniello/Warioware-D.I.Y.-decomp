/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_SEARCHlStop ov030_0223c250_usa_m2c_sweep_sp2p4_natural
#define DWCi_SETTINGlGetSsid ov030_0223c874_usa_m2c_sweep_sp2p4_natural
#define gDwcUtilApScan target_022557a4
#define WM_ReadStatus target_0209e85c
#define search_callback target_0223c348
#define gDwcUtilSettings target_022557a8
#define WM_Reset target_0209f018
#define WM_End target_0209f050
#define MI_CpuCopy8 target_020956d8
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* Ends the access point scan and the wireless. Returns 0 when the wireless
 * manager refuses. */
int DWCi_SEARCHlStop(void)
{
    gDwcUtilApScan->stopping = 1;
    WM_ReadStatus(&gDwcUtilApScan->wmState);
    if (gDwcUtilApScan->wmState != WM_STATE_IDLE) {
        if (WM_Reset(search_callback) != WM_ERRCODE_OPERATING) {
            return 0;
        }
        do {
            WM_ReadStatus(&gDwcUtilApScan->wmState);
        } while (gDwcUtilApScan->wmState != WM_STATE_IDLE);
    }
    if (WM_End(search_callback) != WM_ERRCODE_OPERATING) {
        return 0;
    }
    return 1;
}

void DWCi_SETTINGlGetSsid(u8 *ssid)
{
    MI_CpuCopy8(gDwcUtilSettings->edit.ssid, ssid, sizeof(gDwcUtilSettings->edit.ssid));
}
