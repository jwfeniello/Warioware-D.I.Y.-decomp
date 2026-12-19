/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define scrollbar_isTrigger ov030_0223befc_usa_m2c_sweep_sp2p4_frame_8
#define scrollbar_calcRect target_0223bfd4
#define DWCi_TPlCheckRepeat target_02243e8c
#define DWCi_TPlCheckTrigger target_02243e04
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* The part of the scroll bar the pen pushes, 0 for none: parts 1-3 repeat
 * while the pen stays down, part 4 (the bar itself) does not. */
u32 scrollbar_isTrigger(void)
{
    UtilRect rect;
    u32 part;

    scrollbar_calcRect(1, &rect);
    if (DWCi_TPlCheckRepeat(&rect)) {
        return 1;
    }
    for (part = 2; (int)part <= 3; part++) {
        scrollbar_calcRect(part, &rect);
        if (DWCi_TPlCheckRepeat(&rect)) {
            return part;
        }
    }
    scrollbar_calcRect(4, &rect);
    if (DWCi_TPlCheckTrigger(&rect)) {
        return 4;
    }
    return 0;
}
