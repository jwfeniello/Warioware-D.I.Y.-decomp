/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NHTTPi_encodeUrlChar ov030_0224893c_usa_local
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* Writes one character of a URL-encoded value: as it is, "+" for a space, or
 * %XX. Returns how many characters it took. */
int NHTTPi_encodeUrlChar(s8 *dest, int character)
{
    int low;
    int high;
    int digit;
    int digit2;

    if (character == ' ') {
        dest[0] = '+';
        return 1;
    }
    if ((character >= '0' && character <= '9') || (character >= 'A' && character <= 'Z') ||
        (character >= 'a' && character <= 'z')) {
        dest[0] = character;
        return 1;
    }
    high = (character >> 4) & 0xF;
    dest[0] = '%';
    if (high < 10) {
        digit2 = high + '0';
    } else {
        digit2 = high + ('A' - 10);
    }
    low = character & 0xF;
    dest[1] = digit2;
    if (low < 10) {
        digit = low + '0';
    } else {
        digit = low + ('A' - 10);
    }
    dest[2] = digit;
    return 3;
}
