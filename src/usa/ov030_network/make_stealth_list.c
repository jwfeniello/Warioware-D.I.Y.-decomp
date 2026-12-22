#include "wwdiy/dwc_core.h"
#include "wwdiy/decls/main_lib_nitro.h"

extern u8 str_Wayport2FREESPOTNINTENDOWFC[];
extern u8 str_NINTENDOWFC[];
extern u8 str_NWCUSBAP_0224f1c0[];
u32 MakeUserList();

/* Lists the SSIDs to call by name: the settings' and those that Nintendo's
 * USB connector and the hotspots of two providers have. */
s32 MakeStealthList(AcSearchWork *search) {
    u32 mode;
    s32 count;
    AcTarget *target;

    target = search->targets;
    count = MakeUserList();
    target += count;
    mode = search->mode;
    if ((mode != AC_MODE_ALL) && (mode != AC_MODE_NWCUSBAP)) {
    } else {
        MI_CpuCopy8(str_NWCUSBAP_0224f1c0, target->ssid, 8);
        target->length = 8;
        target->type = AC_TARGET_NWCUSBAP;
        count = (u8) (count + 1);
        target += 1;
    }
    mode = search->mode;
    if ((mode != AC_MODE_ALL) && (mode != AC_MODE_WAYPORT)) {
    } else {
        MI_CpuCopy8(str_Wayport2FREESPOTNINTENDOWFC, target->ssid, 8);
        target->length = 8;
        target->type = AC_TARGET_WAYPORT;
        count = (u8) (count + 1);
        target += 1;
    }
    mode = search->mode;
    if ((mode != AC_MODE_ALL) && (mode != AC_MODE_NINTENDOWFC)) {
    } else {
        MI_CpuCopy8(str_NINTENDOWFC, target->ssid, 0xB);
        target->length = 0xB;
        target->type = AC_TARGET_NINTENDOWFC;
        count = (u8) (count + 1);
    }
    return (s32)count;
}
