/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PackByteIntoHalfword main_0201a6dc_usa_semantic_lines
#define ByteSwap16 target_02019234_a2
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;

u16  ByteSwap16(u16, s32);

/* Stores the low byte of *source in the high byte of the packet header
 * word *destination; with reverseBytes the header is byte-swapped, so it
 * goes to the low byte. GetPacketHighByte (0x0201d360) probably reads it
 * back. ByteSwap16 takes one argument; the second is a leftover that the
 * retail register use needs. */
void PackByteIntoHalfword(u16 *source, u16 *destination, s32 reverseBytes) {
    s32 old;
    s32 cleared;
    s32 result;

    old = *destination;
    if (reverseBytes != 0) {
        cleared = old & ~0xFF;
        *destination = cleared;
        u32 field = (u32)((u16) (*source << 8));
        result = *destination | ByteSwap16(field, (s32) cleared);
    } else {
        *destination = old & ~0xFF00;
        result = *destination | (u16) (*source << 8);
    }
    *destination = result;
}
