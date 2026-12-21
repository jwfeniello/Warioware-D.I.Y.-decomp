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
