/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define nd_setAttr ov030_02248dc4_usa_SetDownloadAttribute
#define gNdError target_022566b0
#define DWCi_Ndi_strlen target_0224a708
#define gNdAttrs target_022566bc
#define gNdAlloc target_022566a0
#define DWCi_Ndi_getEncodeLenBASE64 target_02248fb0
#define DWCi_Ndi_encodeBASE64 target_02248fcc
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* Keeps attribute `index` as base64; an empty text leaves it unset. */
extern "C" int nd_setAttr(int index, const char *text)
{
    if (*text) {
        if (DWCi_Ndi_strlen(text) > 10) {
            gNdError = ND_ERROR_PARAMETER;
            return 0;
        }
        int length = DWCi_Ndi_strlen(text);
        if (length > 10) {
            gNdError = ND_ERROR_PARAMETER;
            return 0;
        }
        char *encoded = (char *)gNdAlloc(DWCi_Ndi_getEncodeLenBASE64(length) + 1, 4);
        gNdAttrs[index] = encoded;
        if (!encoded) {
            gNdError = ND_ERROR_MEMORY;
            return 0;
        }
        int size = DWCi_Ndi_encodeBASE64(encoded, text, length);
        gNdAttrs[index][size] = 0;
    }
    return 1;
}
