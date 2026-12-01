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
M2C_UNK target_02088554();
extern s32 target_02007994();
extern s32 target_02007a08();
s32 target_02001304();

u32 main_02007a6c_usa_refined(void *arg0, M2C_UNK *arg1, s32 arg2, s32 arg3, int arg4) {
    void *sp4;
    s32 temp_r0;
    u32 temp_r0_2;
    u32 var_r5;

    sp4 = NULL;
    var_r5 = arg4;
    temp_r0 = target_02001304(arg1, 0);
    target_02088554(temp_r0, &sp4);
    temp_r0_2 = M2C_FIELD(sp4, u32 *, 8);
    if (var_r5 == 0) {
        var_r5 = temp_r0_2;
    }
    if (var_r5 > temp_r0_2) {
        var_r5 = temp_r0_2;
    }
    if (M2C_FIELD(arg0, s32 *, 4) == 0) {
        target_02007994(arg0, var_r5 >> 1);
    }
    target_02007a08(arg0, arg2, M2C_FIELD(sp4, s32 *, 0xC), arg3, var_r5);
    if (temp_r0 != 0) {
        target_0200274c(temp_r0);
    }
    return var_r5;
}

