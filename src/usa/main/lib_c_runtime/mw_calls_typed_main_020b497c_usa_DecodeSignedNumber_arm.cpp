/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DecodeSignedNumber main_020b497c_usa_DecodeSignedNumber
/* NAMES END */
#include "wwdiy/nitro_libs.h"

/* Reads a signed number of the exception data, which takes one to four bytes:
 * the lowest bits of the first byte tell (0: one, 01: two, 011: three, 111:
 * four), the rest of it is the highest part. Returns the address behind it. */
extern "C" u8 *DecodeSignedNumber(u8 *data, int *number) {
    int first = *(s8 *)data;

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
