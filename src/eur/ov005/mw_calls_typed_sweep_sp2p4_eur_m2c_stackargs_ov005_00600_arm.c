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
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
void target_02005c50(void *, s32);
void target_0200a9ac(void *);
void target_0200aacc(void *, s16);

void ov005_021fc2fc_eur_m2c_stackargs_sweep_sp2p4_byte(void *arg0) {
    void *temp_r4;

    if (M2C_FIELD(arg0, u8 *, 0x2620) == 0) {
        return;
    }
    M2C_FIELD(arg0, s8 *, 0x2621) = 1;
    temp_r4 = ((void *)arg0) + 0x2F0C;
    if (((u32) (M2C_FIELD(temp_r4, u8 *, 0x20) << 0x1C) >> 0x1F) != 0) {
        M2C_FIELD(temp_r4, u8 *, 0xDF) = (u8) ((M2C_FIELD(temp_r4, u8 *, 0xDF) & ~1) | 1);
        target_0200aacc(((void *)temp_r4) + 0xC8, 0x3F);
        target_0200a9ac(((void *)temp_r4) + 0xC8);
    }
    target_02005c50(((void *)arg0) + 0x4C708, 0xF);
}

