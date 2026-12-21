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
