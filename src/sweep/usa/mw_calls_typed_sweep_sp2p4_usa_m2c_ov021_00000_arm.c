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
 target_02005b84();
 target_0200aa2c();
 target_0200ea20();
 target_0200ef44();
 target_0200f084();
 target_021ecd9c();
extern M2C_UNK target_020c94f4;
extern s32 target_020c0b70;
s32 target_020b3f68();

void ov021_021eaa20_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    M2C_FIELD(&target_020c94f4, s32 *, 0x64) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x68) = 1;
    M2C_FIELD(&target_020c94f4, s32 *, 0x6C) = 2;
    M2C_FIELD(arg0, u16 *, 0x44C7C) = (u16) ((M2C_FIELD(arg0, u16 *, 0x44C7C) & ~0xC00) | 0x400);
    target_02005b84(((void *)arg0) + 0x411C8, 0x1C6);
    target_021ecd9c(arg0, 3);
}

void ov021_021eaac8_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    M2C_FIELD(&target_020c94f4, s32 *, 0x64) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x68) = 1;
    M2C_FIELD(&target_020c94f4, s32 *, 0x6C) = 2;
    M2C_FIELD(arg0, u16 *, 0x44C7C) = (u16) ((M2C_FIELD(arg0, u16 *, 0x44C7C) & ~0xC00) | 0x400);
    target_02005b84(((void *)arg0) + 0x411C8, 0x1C7);
    target_021ecd9c(arg0, 2);
}

void ov021_021ecd9c_usa_m2c_sweep_sp2p4_natural(void *arg0) {
    target_0200aa2c(arg0 + 0x460F4);
    target_0200ef44(arg0 + 0x4602C, 0x180, 0x5A);
    target_0200ea20(arg0 + 0x4602C, 1);
    target_0200f084(arg0 + 0x4602C, 0x80, 0x5A, (u16) target_020b3f68(0xB40, target_020c0b70), 4);
    M2C_FIELD(arg0, u16 *, 0x46190) = (u16) ((M2C_FIELD(arg0, u16 *, 0x46190) & ~0xC00) | 0x400);
    M2C_FIELD(arg0, s8 *, 0x4619C) = 0;
}

