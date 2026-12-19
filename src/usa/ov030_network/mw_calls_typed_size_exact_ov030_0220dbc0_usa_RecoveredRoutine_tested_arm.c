/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MakeAroundList ov030_0220dbc0_usa_RecoveredRoutine
#define str_FREESPOTNINTENDOWFC target_0224bc2c
#define MakeUserList target_0220dd0c
#define MI_CpuCopy8 target_020956d8
/* NAMES END */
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
