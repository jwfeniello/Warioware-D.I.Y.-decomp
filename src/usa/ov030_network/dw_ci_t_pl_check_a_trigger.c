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
