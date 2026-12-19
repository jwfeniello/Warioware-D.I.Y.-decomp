/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define search_renewInfo ov030_0223c3ac_usa_Function
#define gDwcUtilApScan target_022557a4
#define memcmp target_020a8d1c
#define MI_CpuCopy8 target_020956d8
#define DC_InvalidateRange target_02093df0
#define gDwcUtilNoBssid target_0224ee48
#define WM_GetOtherElements target_0209ec90
#define gDwcUtilWpaOui target_0224ee44
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* Takes a scan's results into the list of access points: each station that
 * has a name and is no DS game updates its entry or takes a free one. (Plain
 * indexing of bssDesc gives other registers.) */
extern "C" void search_renewInfo(WmScanResult *result)
{
    struct {
        ApEntry *entries;          /* unused; retail keeps the word before the elements */
        WmOtherElements elements;
    } frame;
    ApEntry *entries;
    int i;

    entries = gDwcUtilApScan->entries;
    DC_InvalidateRange(gDwcUtilApScan->scanBuffer, sizeof(gDwcUtilApScan->scanBuffer));
    for (i = 0; i < result->bssDescCount; i++) {
        WmBssDesc *desc = *(WmBssDesc **)((u8 *)result->bssDesc + i * 4);
        ApEntry *entry;
        int slot;

        if (desc->ssid[0] == 0 || desc->gameInfoLength != 0) {
            continue;
        }
        for (slot = 0; slot < AP_SCAN_MAX; slot++) {
            if (memcmp(desc->bssid, entries[slot].bssid, 6) == 0) {
                break;
            }
        }
        if (slot == AP_SCAN_MAX) {
            for (slot = 0; slot < AP_SCAN_MAX; slot++) {
                if (memcmp(entries[slot].bssid, gDwcUtilNoBssid, 6) == 0) {
                    break;
                }
            }
            if (slot == AP_SCAN_MAX) {
                return;
            }
        }
        entry = &entries[slot];
        MI_CpuCopy8(desc->bssid, entry->bssid, 6);
        MI_CpuCopy8(desc->ssid, entry->ssid, 32);
        entry->linkLevel = result->linkLevel[i];
        if ((desc->capaInfo & WM_CAPA_PRIVACY) == 0) {
            entry->security = AP_SECURITY_OPEN;
        } else {
            int count;
            int j;
            entry->security = AP_SECURITY_WEP;
            WM_GetOtherElements(&frame.elements, desc);
            count = frame.elements.count;
            for (j = 0; j < count; j++) {
                WmElement *element = &frame.elements.element[j];
                if (element->id == WM_ELEMENT_RSN) {
                    entry->security = AP_SECURITY_WPA;
                    break;
                }
                if (element->id == WM_ELEMENT_VENDOR && element->length >= 4) {
                    if (memcmp(element->body, gDwcUtilWpaOui, 4) == 0) {
                        entry->security = AP_SECURITY_WPA;
                        break;
                    }
                }
            }
        }
    }
}
