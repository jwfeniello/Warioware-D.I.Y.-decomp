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


M2C_UNK target_0201eef0();
M2C_UNK target_0201ef1c();
M2C_UNK target_0201ef74();
M2C_UNK target_0201f2f0();

void main_02020800_usa_refined(void *arg0, void *arg1) {
    u16 temp_r1;

    if (M2C_FIELD(arg1, u16 *, 2) != 0) {
        target_0201ef74(arg0, 5);
        target_0201ef1c(arg0, 0xA);
        return;
    }
    temp_r1 = M2C_FIELD(arg1, u16 *, 4);
    switch (temp_r1) {
    case 10:
        target_0201eef0(arg0, 0xA);
        target_0201f2f0(arg0, 1);
        return;
    case 11:
        return;
    default:
        target_0201ef74(arg0, 5);
        target_0201ef1c(arg0, 0xA);
        return;
    }
}

