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
extern u8 target_02255738;

void ov030_02232f3c_usa_m2c_sweep_sp2p4_natural(s32 arg0, s32 arg1) {
    s32 temp_r2;
    void *temp_r3;
    void *temp_r4;

    if (arg0 >= (s32) M2C_FIELD(M2C_FIELD(&target_02255738, void **, 4), u8 *, 0x51)) {
        return;
    }
    temp_r2 = arg0 * 0x2A;
    temp_r4 = M2C_FIELD((M2C_FIELD(&target_02255738, void **, 4) + (arg1 * 4)), void **, 0x10);
    M2C_FIELD(temp_r4, u16 *, 4) = (u16) ((M2C_FIELD(temp_r4, u16 *, 4) & ~0x3FF) | M2C_FIELD((M2C_FIELD(&target_02255738, void **, 4) + (M2C_FIELD((M2C_FIELD(M2C_FIELD(&target_02255738, void **, 4), s32 *, 0) + temp_r2), u8 *, 0x28) * 2)), u16 *, 0x42));
    temp_r3 = M2C_FIELD((M2C_FIELD(&target_02255738, void **, 4) + (arg1 * 4)), void **, 0x24);
    M2C_FIELD(temp_r3, u16 *, 4) = (u16) ((M2C_FIELD(temp_r3, u16 *, 4) & ~0x3FF) | M2C_FIELD((M2C_FIELD(&target_02255738, void **, 4) + (M2C_FIELD((M2C_FIELD(M2C_FIELD(&target_02255738, void **, 4), s32 *, 0) + temp_r2), u16 *, 0x26) * 2)), u16 *, 0x48));
}

