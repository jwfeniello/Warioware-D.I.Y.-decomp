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


M2C_UNK target_020962fc();

void main_020250ac_eur_m2c(void *arg0) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r1;
    s32 temp_r1_2;
    s32 temp_r1_3;
    s32 temp_r1_4;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x7C);
    if ((temp_r0 != 0) && (temp_r1 = M2C_FIELD(arg0, s32 *, 0x31C8), (temp_r1 != 0))) {
        target_020962fc(temp_r0, temp_r1, M2C_FIELD(arg0, s32 *, 0x8C) * 0xC);
    }
    temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x80);
    if ((temp_r0_2 != 0) && (temp_r1_2 = M2C_FIELD(arg0, s32 *, 0x31CC), (temp_r1_2 != 0))) {
        target_020962fc(temp_r0_2, temp_r1_2, M2C_FIELD(arg0, s32 *, 0x8C) * 4);
    }
    temp_r0_3 = M2C_FIELD(arg0, s32 *, 0x84);
    if ((temp_r0_3 != 0) && (temp_r1_3 = M2C_FIELD(arg0, s32 *, 0x31D0), (temp_r1_3 != 0))) {
        target_020962fc(temp_r0_3, temp_r1_3, M2C_FIELD(arg0, s32 *, 0x8C));
    }
    temp_r0_4 = M2C_FIELD(arg0, s32 *, 0x88);
    if ((temp_r0_4 != 0) && (temp_r1_4 = M2C_FIELD(arg0, s32 *, 0x31D4), (temp_r1_4 != 0))) {
        target_020962fc(temp_r0_4, temp_r1_4, M2C_FIELD(arg0, s32 *, 0x8C) * M2C_FIELD(arg0, s32 *, 0x1C));
    }
    if (M2C_FIELD(arg0, u8 *, 3) != 0) {
        M2C_FIELD(arg0, u8 *, 0x31F4) = (u8) M2C_FIELD(arg0, u8 *, 2);
        M2C_FIELD(arg0, u8 *, 3) = 0U;
    }
}

