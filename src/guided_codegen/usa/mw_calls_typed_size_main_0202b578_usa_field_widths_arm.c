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


extern s32 target_0219f920;
s32 target_020076b4(M2C_UNK *);
s32 target_02098d78(M2C_UNK *, s32);
s32 target_02098dc0(M2C_UNK *);
s32 target_02098f24(void *, s32, s32);
void target_02098f04(M2C_UNK *, s32 *, s32);
void target_02098f14(M2C_UNK *, s32, s32);

void main_0202b578_usa_field_widths(void *arg0, s32 *arg1, s32 arg2, u8 arg3, u8 arg4, u8 arg5, u8 arg6) {
    if (target_02098d78(arg0 + 0x28B58, (s32) arg3) == 0) {
        return;
    }
    if (arg4 == 0) {
        target_020076b4(&target_0219f920);
        target_02098f24(arg0 + 0x28B58, 0x100, 0);
    }
    if (arg6 != 0) {
        target_020076b4(&target_0219f920);
        if (arg4 != 0) {
            target_02098f04(arg0 + 0x28B58, arg1, (s32) arg5);
        } else {
            target_02098f04(arg0 + 0x28B58, (u8 *)arg1 + 0x100, (s32) arg5 - 0x100);
        }
        M2C_FIELD(arg0, s32 *, 0x28B18) = 1;
        return;
    }
    target_020076b4(&target_0219f920);
    if ((u8) arg4 != 0) {
        target_02098f14(arg0 + 0x28B58, (s32) arg1, (s32) arg5);
    } else {
        target_02098f14(arg0 + 0x28B58, (s32) ((u8 *)arg1 + 0x100), (s32) arg5 - 0x100);
    }
    target_02098dc0(arg0 + 0x28B58);
}
