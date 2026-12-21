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
