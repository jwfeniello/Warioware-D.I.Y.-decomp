/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UtilAcWcm_GetApList ov030_02226020_usa_refined
#define WCM_LockApList target_02086d08
#define MIi_CpuCopy32 target_02095540
#define WCM_CountApList target_02086cb0
/* NAMES END */
#include "wwdiy/dwc_core.h"

void WCM_LockApList();
void MIi_CpuCopy32();
s32 *target_02086d84();        /* WCM_PointApList */
s32 WCM_CountApList();

/* Copies up to maxCount of the access points found (AcBeacon); returns how
 * many there are. */
s32 UtilAcWcm_GetApList(s32 out, s32 maxCount) {
    s32 dest = out;
    s32 count;
    s32 i;

    WCM_LockApList(1);
    count = WCM_CountApList();
    if (count > 0) {
        i = 0;
        if (count > 0) {
next:
            if (i < maxCount) {
                MIi_CpuCopy32(target_02086d84((u16) i), dest, 0xC0);
                i += 1;
                dest += 0xC0;
                if (i < count) {
                    goto next;
                }
            }
        }
    }
    WCM_LockApList(0);
    return count;
}
