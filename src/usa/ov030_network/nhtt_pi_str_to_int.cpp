#include "wwdiy/dwc_move.h"

/* The value of up to 10 decimal digits, with spaces before and after them; -1
 * for anything else or a value that is too big. */
extern "C" int NHTTPi_strToInt(const void *source, int length)
{
    const signed char *text = (const signed char *)source;
    if (length > 10)
        return -1;
    int i = 0;
    int value = 0;
    int started = 0;
    for (; i < length; i++) {
        int character = text[i];
        if (started && (character == ' ' || !character))
            break;
        if (!started && character == ' ')
            continue;
        if (character < '0' || character > '9')
            return -1;
        int old = value;
        started = 1;
        value = character + value * 10 - '0';
        if (old > value)
            return -1;
    }
    return value;
}
