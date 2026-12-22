typedef unsigned short u16;
typedef unsigned char u8;

#include "wwdiy/decls/main_wireless.h"

/* Bits 0-3 of a packet's header, always 0 in the packets this code
 * builds. With `reverseBytes` the header is byte-swapped. */
int GetPacketType(const u16 *header, int reverseBytes)
{
    u16 value = *header;

    if (reverseBytes != 0) {
        value = ByteSwap16(value);
    }
    return value & 0xF;
}

/* The high byte of a packet's header: the number of the packet in its
 * window. */
u8 GetMpPacketNumber(const u16 *header, int reverseBytes)
{
    u16 value = *header;

    if (reverseBytes != 0) {
        value = ByteSwap16(value);
    }
    return (u8)((int)value >> 8);
}
