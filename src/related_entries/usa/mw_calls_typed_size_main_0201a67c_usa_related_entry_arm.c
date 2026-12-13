/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PackNibbleIntoHalfword main_0201a67c_usa_related_entry
#define ByteSwap16 target_02019234
/* NAMES END */
typedef unsigned short u16;
typedef unsigned int u32;

u16 ByteSwap16(u16 value);

/* Stores the low 4 bits of *source in bits 4-7 of the packet header word
 * *destination; with reverseBytes the header is byte-swapped, so they go
 * to bits 12-15. GetPacketNibble (0x0201d380) probably reads them back. */
void PackNibbleIntoHalfword(const u16 *source, u16 *destination, int reverseBytes) {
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
