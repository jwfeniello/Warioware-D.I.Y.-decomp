/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_TPlGet ov030_02244004_usa_DWCi_TPlGet
#define gDwcUtilInput target_022557ec
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* Where the pen is, or where it was last. Returns whether it is down. */
u8 DWCi_TPlGet(UtilPoint *point)
{
    UtilInput *input;
    if ((SHARED_KEYS & SHARED_KEYS_LID) >> 15)
        return 0;
    input = gDwcUtilInput.input;
    if (!gDwcUtilInput.input->touching) {
        *point = gDwcUtilInput.input->prevPoint;
        return 0;
    }
    *point = gDwcUtilInput.input->point;
    return 1;
}
