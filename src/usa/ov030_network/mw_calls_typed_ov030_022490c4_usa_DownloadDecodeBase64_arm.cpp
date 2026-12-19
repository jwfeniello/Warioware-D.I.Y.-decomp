/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_Ndi_decodeBASE64 ov030_022490c4_usa_DownloadDecodeBase64
#define nd_decodeChar target_02248f4c
#define nd_getNchar target_02248f04
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* Decodes `length` characters of base64. Returns the number of bytes. */
extern "C" int DWCi_Ndi_decodeBASE64(void *dest, const void *source, int length)
{
    signed char *out = (signed char *)dest;
    const u8 *text = (const u8 *)source;
    u8 group[5];
    int value;
    int count;
    int total;
    total = 0;
    count = nd_getNchar(group, text, 4);
    value = 0;
    while (count > 0 && value >= 0) {
        signed char bytes[3];
        bytes[0] = 0;
        bytes[1] = 0;
        bytes[2] = 0;
        value = nd_decodeChar(group[0]);
        if (value >= 0) {
            bytes[0] = value << 2;
            value = nd_decodeChar(group[1]);
            if (value >= 0) {
                bytes[0] |= value >> 4;
                bytes[1] = value << 4;
                value = nd_decodeChar(group[2]);
                if (value >= 0) {
                    bytes[1] |= value >> 2;
                    bytes[2] = value << 6;
                    value = nd_decodeChar(group[3]);
                    if (value >= 0)
                        bytes[2] |= value;
                }
            }
        }
        for (int i = 0; i < count - 1; i++)
            *out++ = bytes[i];
        text += count;
        total += count - 1;
        length -= 4;
        if (length <= 0)
            break;
        count = nd_getNchar(group, text, 4);
    }
    return total;
}
