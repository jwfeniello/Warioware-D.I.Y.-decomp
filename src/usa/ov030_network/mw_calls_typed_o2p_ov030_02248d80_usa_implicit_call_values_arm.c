/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_Ndi_freeAttr ov030_02248d80_usa_implicit_call_values
#define gNdAttrs target_022566bc
#define DWCi_NdSetAttr target_02248e94
#define gNdFree target_022566b4
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* Forgets the attributes of DWCi_NdSetAttr. */
void DWCi_Ndi_freeAttr(void)
{
    int i;

    i = 0;
    do {
        if (gNdAttrs[i] != 0) {
            gNdFree(gNdAttrs[i]);
            gNdAttrs[i] = 0;
        }
        i = i + 1;
    } while (i < 3);
}
