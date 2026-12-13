/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

extern u32 target_0220c9b8(u32);
extern u32 target_0220ecd8(u32);
extern u32 target_0220ed84(u32);

s32 ov030_0220cdc0_usa_operand_width(void *arg0) {
    struct Flags {
        unsigned char mode : 4;
        unsigned char other : 4;
    };
    u32 context = target_0220c9b8(16);
    unsigned state;

    state = ((struct Flags *)((u8 *)context + 0xD0C))->mode;
    if ((state == 0 || state == 4) &&
        (((int)*(u16 *)((u8 *)arg0 + 44) >> 4) & 1) == 1 &&
        target_0220ed84((u32)arg0 + 12) == 1) {
        return 6;
    }

    state = ((struct Flags *)((u8 *)context + 0xD0C))->mode;
    if ((state == 0 || state == 5) &&
        (((int)*(u16 *)((u8 *)arg0 + 44) >> 4) & 1) == 1 &&
        target_0220ecd8((u32)arg0 + 12) == 1) {
        return 7;
    }
    return -1;
}
