#include "wwdiy/dwc_core.h"
#include "wwdiy/decls/ov030_network.h"


/* Notes that an access point without a name was heard on a channel (1-13). */
void DWCi_AC_SetStealthChannel(u32 channel) {
    AcSearchWork *search;

    search = DWCi_AC_GetMemPtr(AC_MEM_SEARCH);
    search->stealthChannels = search->stealthChannels | (1 << ((channel > 0xdu ? 0xdu : channel) - 0x1));
    return;
}
