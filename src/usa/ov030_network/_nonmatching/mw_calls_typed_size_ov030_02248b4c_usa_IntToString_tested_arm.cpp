/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NHTTPi_intToStr ov030_02248b4c_usa_IntToString
#define gNhttpPowersOfTen target_0224f09c
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* Writes a number in decimal, without an end; with dest = 0 only counts.
 * Returns the number of digits. */
extern "C" int NHTTPi_intToStr(void *dest, u32 value)
{
    char *out = (char *)dest;
    const NhttpPowersOfTen &powers = gNhttpPowersOfTen;
    int started, digits, i;
    started = 0;
    digits = 0;
    i = 0;
    for (; i < 9; i++) {
        u32 divisor = powers.value[i];
        if (value >= divisor) {
            u32 digit = value / divisor;
            if (out)
                out[digits] = digit + '0';
            started = 1;
            value -= digit * divisor;
            digits++;
        } else if (started) {
            if (out)
                out[digits] = '0';
            digits++;
        }
    }
    if (out)
        out[digits] = value + '0';
    return digits + 1;
}
