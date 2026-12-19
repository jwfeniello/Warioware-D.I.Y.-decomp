/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define nd_strAlloc ov030_022491ec_usa_cache_types
#define DWCi_Ndi_strlen target_0224a708
#define gNd target_02256694
#define DWCi_Ndi_memcpy target_0224a734
/* NAMES END */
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
