#include "wwdiy/dwc_core.h"

extern u8 str_FREESPOTNINTENDOWFC[];
u8 MakeUserList(AcSearchWork *);
void MI_CpuCopy8(void *, u32, u32);

/* Lists the SSIDs that answer by themselves: the settings' and "FREESPOT". */
u8 MakeAroundList(AcSearchWork *search) {
    AcTarget *target = search->targets;
    u8 count = MakeUserList(search);
    u32 mode;

    target += count;
    mode = search->mode;
    if (mode == AC_MODE_ALL || mode == AC_MODE_FREESPOT) {
        MI_CpuCopy8(str_FREESPOTNINTENDOWFC, (u32)target->ssid, 8U);
        target->length = 8;
        target->type = AC_TARGET_FREESPOT;
        count += 1;
    }
    return count;
}
