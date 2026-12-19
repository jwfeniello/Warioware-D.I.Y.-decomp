/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_AC_SetStealthChannel ov030_0220e088_usa_linear_expressions
#define DWCi_AC_GetMemPtr target_0220c9b8
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern AcSearchWork *DWCi_AC_GetMemPtr(u32);

/* Notes that an access point without a name was heard on a channel (1-13). */
void DWCi_AC_SetStealthChannel(u32 channel) {
    AcSearchWork *search;

    search = DWCi_AC_GetMemPtr(AC_MEM_SEARCH);
    search->stealthChannels = search->stealthChannels | (1 << ((channel > 0xdu ? 0xdu : channel) - 0x1));
    return;
}
