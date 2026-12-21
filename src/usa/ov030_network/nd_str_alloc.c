#include "wwdiy/dwc_move.h"

/* A copy of a text in the download client's memory, or 0. */
char *nd_strAlloc(const char *text)
{
    char *copy;
    int length;

    length = DWCi_Ndi_strlen(text);
    copy = gNd.alloc(length + 1, 4);
    if (copy != NULL) {
        DWCi_Ndi_memcpy(copy, text, length);
        copy[length] = 0;
    }
    return copy;
}
