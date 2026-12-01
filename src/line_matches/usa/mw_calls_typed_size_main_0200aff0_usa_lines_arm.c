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


M2C_UNK target_0200274c();
M2C_UNK target_020884bc();
M2C_UNK target_020896ec();
M2C_UNK target_02089710();
M2C_UNK target_02095860();
u32 * target_02001304();
u32 * target_02002730();

void main_0200aff0_usa_lines(s32 arg0, M2C_UNK arg1, s32 arg2, s32 arg3) {
    struct { u8 bytes[36]; } sp4;
    void *sp0;
    u32 *var_r6;
    s32 temp_r2;
    u32 *temp_r0;

    var_r6 = target_02001304(arg1, 0);
    if (arg3 != 0) {
        temp_r0 = target_02002730((u32) *var_r6 >> 8, 0);
        target_02095860(var_r6, temp_r0);
        if (var_r6 != NULL) {
            target_0200274c(var_r6);
        }
        var_r6 = temp_r0;
    }
    sp0 = NULL;
    target_020884bc(var_r6, &sp0);
    target_020896ec(&sp4);
    temp_r2 = M2C_FIELD(sp0, s32 *, 8);
    if ((temp_r2 >= 0x10) && (temp_r2 <= 0x200010)) {
        if (arg0 & 0x10) {
            target_02089710(sp0, arg2, 1, &sp4);
        }
        if (arg0 & 0x20) {
            target_02089710(sp0, arg2, 2, &sp4);
        }
    }
    if (var_r6 != NULL) {
        target_0200274c(var_r6);
    }
}

