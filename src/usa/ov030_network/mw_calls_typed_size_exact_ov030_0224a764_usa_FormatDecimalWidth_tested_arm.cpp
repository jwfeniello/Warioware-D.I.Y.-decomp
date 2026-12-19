/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_Ndi_intToStrFigure ov030_0224a764_usa_FormatDecimalWidth
#define gNdPowersOfTen target_0224f13c
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* Writes a number below 10^17 with at least `digits` digits, without an end.
 * Returns how many it wrote, -1 when the number is too big. */
extern "C" int DWCi_Ndi_intToStrFigure(char *dest, u64 value, int digits)
{
    int i;
    int size = 0;
    if (value >= 100000000000000000ULL)
        return -1;
    int started;
    i = 0;
    started = 0;
    for (; i < 16; i++) {
        u64 place = gNdPowersOfTen[i];
        if (value >= place) {
            unsigned digit = value / place;
            value -= digit * place;
            dest[size] = digit + '0';
            started = 1;
            ++size;
        } else if (started || 17 - i <= digits) {
            dest[size] = '0';
            ++size;
        }
    }
    dest[size] = value + '0';
    return size + 1;
}
