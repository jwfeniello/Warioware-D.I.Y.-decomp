/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_SETTINGlSetRaku ov030_0223cbb8_usa_variable_lifetimes
#define MI_CpuFill8 target_0209561c
#define MI_CpuCopy8 target_020956d8
#define gDwcUtilSettings target_022557a8
#define DWCi_SETTINGlSet target_0223cadc
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* Saves what "Rakuraku WLAN Start" set the access point up with: its name and
 * WEP keys, all addresses automatic. The volatile accesses keep retail's
 * order. */
void DWCi_SETTINGlSetRaku(const RakuResult *result)
{
    int keyLength;
    const u8 *from;
    SettingWork *work;
    u8 *to;
    int i;

    work = gDwcUtilSettings;
    MI_CpuFill8(&work->edit, 0, 0xEF);
    MI_CpuCopy8(result->ssid, work->edit.ssid, 32);
    switch (*(volatile s32 *)&result->wepMode) {
#define EDIT_WEP_MODE (*(volatile u8 *)&work->edit.wepMode)
    case 1:
        keyLength = 5;
        EDIT_WEP_MODE = (EDIT_WEP_MODE & ~3) | 1;
        break;
    case 2:
        keyLength = 13;
        EDIT_WEP_MODE = (EDIT_WEP_MODE & ~3) | 2;
        break;
    case 3:
        keyLength = 16;
        EDIT_WEP_MODE = (EDIT_WEP_MODE & ~3) | 3;
        break;
    default:
        keyLength = 0;
        EDIT_WEP_MODE = EDIT_WEP_MODE & ~3;
        break;
    }
    from = result->wepKey[0];
    to = work->edit.wepKey[0];
    EDIT_WEP_MODE = EDIT_WEP_MODE & ~0xFC;
    i = 0;
    do {
        MI_CpuCopy8(from, to, keyLength);
        i++;
        to += sizeof(work->edit.wepKey[0]);
        from += sizeof(result->wepKey[0]);
    } while (i < 4);
    *(volatile u8 *)&work->edit.setType = AP_SET_BY_RAKU;
    MI_CpuFill8(work->netmask, 0, 4);
    *(volatile u8 *)&work->autoAddress = 1;
    *(volatile u8 *)&work->autoDns = 1;
    DWCi_SETTINGlSet();
}
