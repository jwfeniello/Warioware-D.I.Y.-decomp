typedef unsigned short u16;
typedef unsigned int u32;

#include "wwdiy/decls/main_wireless.h"

/* Stores the low 4 bits of *source in bits 4-7 of the packet header word
 * *destination; with reverseBytes the header is byte-swapped, so they go
 * to bits 12-15. GetMpPacketPort (0x0201d380) probably reads them back. */
void SetMpPacketPort(const u16 *source, u16 *destination, int reverseBytes) {
    u32 result;

    if (reverseBytes) {
        *destination = *destination & ~0xf000;
        u16 field = (u16)((u32)*source << 28 >> 24);
        result = *destination | ByteSwap16(field);
    } else {
        *destination = *destination & ~0xf0;
        result = *destination | ((u32)*source << 28 >> 24);
    }
    *destination = result;
}
