/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

s8 target_0220e0bc(u8);
u8 target_0220dae0(s32);
u8 target_0220e2f8(void *);

u8 ov030_0220e710_usa_m2c_consensus_sweep_sp2p4_natural(void *arg0) {
    if ((M2C_FIELD(arg0, u16 *, 0xD16) != 0) && (target_0220dae0(2) != 0)) {
        M2C_FIELD(arg0, s8 *, 0xD11) = target_0220e0bc(0U);
        return 5U;
    }
    if ((u32) ((u32) (M2C_FIELD(arg0, u8 *, 0xD0B) << 0x18) >> 0x1C) >= 1U) {
        return 6U;
    }
    return target_0220e2f8(arg0);
}

