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
 target_02008fac();
 target_021e1e3c();
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_021a0ad0;
extern s32 target_021a2c10;

void ov014_021e1994_usa_m2c_sweep_sp2p4_byte_s(void *arg0) {
    target_02008fac(&target_021a0ad0, 0, (target_021a2c10 * 0x14) + (((void *)arg0) + 0x25DC));
    switch (target_021a2c10) {
    case 1:
        M2C_FIELD(&target_020c94f4, s32 *, 0x138) = (s32) (M2C_FIELD(&target_020c94f4, s32 *, 0x138) & ~9);
        return;
    case 0:
        target_021e1e3c(arg0);
        M2C_FIELD(&target_020c94f4, s32 *, 0x138) = (s32) (M2C_FIELD(&target_020c94f4, s32 *, 0x138) | 9);
        return;
    }
}

