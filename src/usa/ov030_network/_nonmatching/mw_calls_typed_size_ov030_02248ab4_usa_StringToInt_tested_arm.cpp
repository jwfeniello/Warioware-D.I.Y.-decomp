/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NHTTPi_strToInt ov030_02248ab4_usa_StringToInt
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* The value of up to 10 decimal digits, with spaces before and after them; -1
 * for anything else or a value that is too big. */
extern "C" int NHTTPi_strToInt(const void *source, int length)
{
    const signed char *text = (const signed char *)source;
    if (length > 10)
        return -1;
    int started, value, i;
    started = 0;
    value = 0;
    i = 0;
    for (; i < length; i++) {
        int character = text[i];
        if (started && (character == ' ' || !character))
            break;
        if (!started && character == ' ')
            continue;
        if (character < '0' || character > '9')
            return -1;
        int old = value;
        value = character + value * 10 - '0';
        started = 1;
        if (old > value)
            return -1;
    }
    return value;
}
