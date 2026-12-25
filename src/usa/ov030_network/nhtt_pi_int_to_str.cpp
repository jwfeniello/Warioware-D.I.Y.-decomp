#include "wwdiy/dwc_move.h"

/* Writes a number in decimal, without an end; with dest = 0 only counts.
 * Returns the number of digits. */
extern "C" int NHTTPi_intToStr(void *dest, u32 value)
{
    char *out = (char *)dest;
    NhttpPowersOfTen powers = gNhttpPowersOfTen;
    int i, digits, started;
    digits = 0;
    i = 0;
    started = 0;
    for (; i < 9; i++) {
        u32 divisor = powers.value[i];
        if (value >= divisor) {
            u32 digit = value / divisor;
            started = 1;
            u32 used = digit * divisor;
            if (out)
                out[digits] = digit + '0';
            value -= used;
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
