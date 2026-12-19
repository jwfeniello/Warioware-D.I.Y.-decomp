/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_TPlCheckATrigger ov030_02243f9c_usa_m2c_sweep_sp2p4_frame_8
#define DWCi_TPlCheckTrigger target_02243e04
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* DWCi_TPlCheckTrigger for an area given by its position and its size. */
int DWCi_TPlCheckATrigger(const UtilRect *area)
{
    UtilRect rect;

    if (((int)(*(u16 *)0x027FFFA8 & SHARED_KEYS_LID) >> 15) != 0) {
        return 0;
    }
    rect.left = area->left;
    rect.top = area->top;
    rect.right = area->left + area->right;
    rect.bottom = area->top + area->bottom;
    return DWCi_TPlCheckTrigger(&rect);
}
