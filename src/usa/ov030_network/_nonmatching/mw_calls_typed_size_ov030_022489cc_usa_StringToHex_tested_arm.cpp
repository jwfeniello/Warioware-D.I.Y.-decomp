/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NHTTPi_strToHex ov030_022489cc_usa_StringToHex
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* The value of up to 8 hexadecimal digits, with spaces before and after them;
 * -1 for anything else or a value over 0x7FFFFFFF. */
extern "C" int NHTTPi_strToHex(const void *source, int length)
{
    const signed char *text = (const signed char *)source;
    if (length > 8 || (length == 8 && text[0] > '7'))
        return -1;
    int started, value, i;
    started = 0;
    value = 0;
    i = 0;
    for (; i < length; i++) {
        signed char character = text[i];
        if (character >= 'A' && character <= 'Z')
            character += 32;
        if (character >= '0' && character <= '9') {
            value = character + (value << 4) - '0';
            started = 1;
        } else if (character >= 'a' && character <= 'f') {
            value = character + (value << 4) - 87;
            started = 1;
        } else {
            if (started && (character == ' ' || !character))
                break;
            if (started || character != ' ')
                return -1;
        }
    }
    return value;
}
