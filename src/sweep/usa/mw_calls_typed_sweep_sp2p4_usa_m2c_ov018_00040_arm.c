/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 target_0200aa2c();
 target_0200f954();
 target_02037bd4();
 target_02037cf8();
 target_021e01e4();
 target_021e973c();
 target_021e9834();
 target_021e9918();
 target_021e99a8();
 target_021e9dac();
 target_021e9fbc();
 target_021ea080();
 target_021ea0ec();
 target_021ea7ec();
 target_021eac94();
extern s32 target_021a2c48;

void ov018_021e6724_usa_m2c_sweep_sp2p4_byte(void *arg0, void *arg1) {
    target_02037bd4(arg0, arg1, 0U, 1, 0);
    target_02037cf8(arg0, arg1, 0, 0);
    target_021e973c(arg0);
    target_021e9834(arg0);
    target_021e9dac(arg0);
    target_021e99a8(arg0);
    target_021ea7ec(arg0);
    target_021eac94(arg0);
    M2C_FIELD(arg0, s32 *, 0x2B744) = 0;
    target_0200f954(((void *)arg0) + 0x3FAC);
    M2C_FIELD(arg0, u8 *, 0x3FD8) = (u8) (M2C_FIELD(arg0, u8 *, 0x3FD8) & ~1);
    M2C_FIELD(arg0, u8 *, 0x4148) = (u8) (M2C_FIELD(arg0, u8 *, 0x4148) & ~1);
    M2C_FIELD(arg0, u8 *, 0x42B8) = (u8) (M2C_FIELD(arg0, u8 *, 0x42B8) & ~1);
    M2C_FIELD(arg0, u8 *, 0x3E68) = (u8) ((M2C_FIELD(arg0, u8 *, 0x3E68) & ~1) | 1);
    target_021ea0ec(arg0);
    M2C_FIELD(arg0, s32 *, 0x2B774) = 0;
    target_021e01e4(arg0);
    target_0200aa2c(((void *)arg0) + 0x51F4, (s16) ((target_021a2c48 * 3) + 0x114));
}

void ov018_021e6820_usa_m2c_sweep_sp2p4_byte(void *arg0, void *arg1) {
    target_02037bd4(arg0, arg1, 0U, 1, 0);
    target_021e9fbc(arg0);
    target_0200f954(((void *)arg0) + 0x411C);
    M2C_FIELD(arg0, u8 *, 0x4148) = (u8) (M2C_FIELD(arg0, u8 *, 0x4148) & ~1);
    M2C_FIELD(arg0, s32 *, 0x2B774) = 0;
    target_021e01e4(arg0);
}

void ov018_021e687c_usa_m2c_sweep_sp2p4_byte(void *arg0, void *arg1) {
    target_02037bd4(arg0, arg1, 0U, 1, 0);
    target_021e9918(arg0);
    target_021ea080(arg0);
    target_021ea7ec(arg0);
    target_021eac94(arg0);
    target_0200f954(((void *)arg0) + 0x428C);
    M2C_FIELD(arg0, u8 *, 0x42B8) = (u8) (M2C_FIELD(arg0, u8 *, 0x42B8) & ~1);
    M2C_FIELD(arg0, s32 *, 0x2B774) = 0;
    target_021e01e4(arg0);
}

void ov018_021e6ce0_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    if (((u32) (M2C_FIELD(arg0, u8 *, 0x4B8D) << 0x19) >> 0x1F) == 0) {
        return;
    }
    target_0200aa2c(((void *)arg0) + 0x4F14, 0x110);
}

