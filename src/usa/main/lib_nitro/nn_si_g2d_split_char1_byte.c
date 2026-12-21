#include "wwdiy/nitro_libs.h"

/* Text reader: takes the next character of a one-byte encoding. */
u8 NNSi_G2dSplitChar1Byte(const u8 **text) {
    u8 character = **text;

    *text += 1;
    return character;
}
