/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_AC_CheckFreespot ov030_0220db74_usa_recovered_types
#define strncmp target_020ab684
#define DWCi_AC_GetMemPtr target_0220c9b8
#define str_FREESPOTNINTENDOWFC target_0224bc2c
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern u32 strncmp(u8 *, u32, u32);
extern AcSearchWork *DWCi_AC_GetMemPtr(u32);
extern u8 str_FREESPOTNINTENDOWFC[];

/* AC_TARGET_FREESPOT if the access point is called "FREESPOT", else 0. */
s32 DWCi_AC_CheckFreespot(AcBeacon *beacon) {
    AcSearchWork *search;
    u8 mode;

    search = DWCi_AC_GetMemPtr(AC_MEM_SEARCH);
    mode = search->mode;
    if ((u32)mode != AC_MODE_ALL) {
    }
    if ((u32)mode == AC_MODE_ALL || (u32)mode == AC_MODE_FREESPOT) {
        if (strncmp(beacon->ssid, (u32)str_FREESPOTNINTENDOWFC, 8) == 0) {
            return AC_TARGET_FREESPOT;
        }
    }
    return 0;
}
