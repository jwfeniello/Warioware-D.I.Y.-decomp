#include "wwdiy/dwc_core.h"

void *DWCi_AC_GetMemPtr(s32);
void MI_CpuFill8(u32, s32, u32);
void MI_CpuCopy8(const void *, u32, u32);

/* Puts an SSID and a WEP key (mode 1: 5, 2: 13, else 16 bytes) in the first
 * setting and makes auto-connect look for that one only. */
void DWC_AC_SetSpecifyAp(const u8 *ssid, const void *wepKey, s32 wepMode) {
    AcSearchWork *search;
    s32 i;
    u32 keyLength;

    search = DWCi_AC_GetMemPtr(AC_MEM_SEARCH);
    search->mode = AC_MODE_USER1;
    MI_CpuFill8((u32) search, 0, 0xF0U);
    for (i = 0; i < 0x20; i++) {
        if (ssid[i] == 0)
            break;
        search->settings[0].ssid[i] = ssid[i];
    }
    if (wepKey == NULL || wepMode == 0) {
        search->settings[0].wepMode = 0;
        return;
    }
    if (wepMode == 1)
        keyLength = 5;
    else if (wepMode == 2)
        keyLength = 13;
    else
        keyLength = 16;
    MI_CpuCopy8(wepKey, (u32) search->settings[0].wepKey, keyLength);
    search->settings[0].wepMode = wepMode;
}
