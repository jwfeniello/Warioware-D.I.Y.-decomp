/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DecodeUnsignedNumber main_020b4a08_usa_DecodeUnsignedNumber
/* NAMES END */
#include "wwdiy/nitro_libs.h"

/* DecodeSignedNumber for numbers without a sign. */
extern "C" u8 *DecodeUnsignedNumber(u8 *data, unsigned *number) {
    unsigned first = *data;

    if (!(first & 1)) {
        *number = first >> 1;
        return data + 1;
    }
    unsigned second = data[1];
    if (!(first & 2)) {
        *number = ((unsigned)(first >> 2) << 8) | second;
        return data + 2;
    }
    unsigned third = data[2];
    if (!(first & 4)) {
        *number = ((unsigned)(first >> 3) << 16) | (second << 8) | third;
        return data + 3;
    }
    unsigned fourth = data[3];
    *number = ((unsigned)(first >> 3) << 24) | (second << 16) | (third << 8) | fourth;
    return data + 4;
}
