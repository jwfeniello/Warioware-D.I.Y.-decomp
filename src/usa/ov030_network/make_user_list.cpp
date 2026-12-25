#include "wwdiy/dwc_core.h"

#pragma always_inline on

/* Makes a target of an SSID; returns 0 if it is empty. */
static inline int SetTarget(AcTarget *target, const u8 *ssid, u8 type)
{
    u8 n;

    for (n = 0; n < 0x20; n++) {
        if (ssid[n] == 0)
            break;
        target->ssid[n] = ssid[n];
    }
    if (n != 0) {
        target->length = n;
        target->type = type;
        return 1;
    }
    return 0;
}

/* Lists the SSIDs of the DS's settings (of one, if the mode names it); one
 * made by AOSS has two. Returns how many there are. */
extern "C" u8 MakeUserList(AcSearchWork *search)
{
    s32 i;
    u8 count = 0;
    AcUserSetting *setting = search->settings;
    AcTarget *target = search->targets;

    for (i = 0; i < 3; i++, setting++) {
        if (search->mode != AC_MODE_ALL && search->mode != i + 1)
            continue;
        if (setting->kind == 0xff)
            continue;
        if (SetTarget(target, setting->ssid, i)) {
            count++;
            target++;
        }
        if (setting->kind == 1 && SetTarget(target, setting->aossSsid, i + 3)) {
            count++;
            target++;
        }
    }
    return count;
}
