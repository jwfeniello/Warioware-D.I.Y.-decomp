#include "wwdiy/dwc_move.h"

#pragma always_inline on
static inline int IsUpper(int character)
{
    return character >= 'A' && character <= 'Z';
}

static inline signed char ToLower(signed char character)
{
    return IsUpper(character) ? character + ('a' - 'A') : character;
}

/* The value of up to 8 hexadecimal digits, with spaces before and after them;
 * -1 for anything else or a value over 0x7FFFFFFF. */
extern "C" int NHTTPi_strToHex(const void *source, int length)
{
    const signed char *text = (const signed char *)source;
    int i, value, started;
    if (length > 8)
        return -1;
    if (length == 8 && text[0] > '7')
        return -1;
    i = 0;
    value = 0;
    started = 0;
    for (; i < length; i++) {
        signed char character = ToLower(text[i]);
        if (character >= '0' && character <= '9') {
            value = character + (value << 4) - '0';
            started = 1;
        } else if (character >= 'a' && character <= 'f') {
            value = character + (value << 4) - ('a' - 10);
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
