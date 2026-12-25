#include "wwdiy/dwc_move.h"

/* Takes a scan's results into the list of access points: each station that
 * has a name and is no DS game updates its entry or takes a free one. */
extern "C" void search_renewInfo(WmScanResult *result)
{
    WmOtherElements elements;
    WmBssDesc *desc;
    int slot;
    int i;
    ApEntry *entries;

    entries = gDwcUtilApScan->entries;
    DC_InvalidateRange(gDwcUtilApScan->scanBuffer, sizeof(gDwcUtilApScan->scanBuffer));
    for (i = 0; i < result->bssDescCount; i++) {
        desc = result->bssDesc[i];
        if (desc->ssid[0] == 0 || desc->gameInfoLength != 0)
            continue;
        for (slot = 0; slot < AP_SCAN_MAX; slot++) {
            if (memcmp(desc->bssid, entries[slot].bssid, 6) == 0)
                break;
        }
        if (slot == AP_SCAN_MAX) {
            for (slot = 0; slot < AP_SCAN_MAX; slot++) {
                if (memcmp(entries[slot].bssid, gDwcUtilNoBssid, 6) == 0)
                    break;
            }
            if (slot == AP_SCAN_MAX)
                return;
        }
        MI_CpuCopy8(desc->bssid, entries[slot].bssid, 6);
        MI_CpuCopy8(desc->ssid, entries[slot].ssid, 32);
        entries[slot].linkLevel = result->linkLevel[i];
        if ((desc->capaInfo & WM_CAPA_PRIVACY) == 0) {
            entries[slot].security = AP_SECURITY_OPEN;
        } else {
            int j;
            entries[slot].security = AP_SECURITY_WEP;
            WM_GetOtherElements(&elements, desc);
            for (j = 0; j < elements.count; j++) {
                if (elements.element[j].id == WM_ELEMENT_RSN) {
                    entries[slot].security = AP_SECURITY_WPA;
                    break;
                }
                if (elements.element[j].id == WM_ELEMENT_VENDOR && elements.element[j].length >= 4 &&
                    memcmp(elements.element[j].body, gDwcUtilWpaOui, 4) == 0) {
                    entries[slot].security = AP_SECURITY_WPA;
                    break;
                }
            }
        }
    }
}
