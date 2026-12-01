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


s32 target_020b3f68(s32, s32);
void target_01ff89bc(void *, s32, s32, u8);
void target_021e93b8(s32 *, s32, s32);

void ov019_02205e54_usa_lines(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 sp4;
    s32 sp0;
    s32 temp_r2;
    s32 var_r5;
    s32 var_r5_2;

    var_r5 = 0;
    do {
        target_01ff89bc((void *) arg3, arg4 + var_r5, arg5, 4U);
        target_01ff89bc((void *) arg3, arg4 + var_r5, arg5 + 0xD, 4U);
        var_r5 += 1;
    } while (var_r5 < 0x14);
    var_r5_2 = 1;
    do {
        target_01ff89bc((void *) arg3, arg4, arg5 + var_r5_2, 4U);
        target_01ff89bc((void *) arg3, arg4 + 0x13, arg5 + var_r5_2, 4U);
        var_r5_2 += 1;
    } while (var_r5_2 < 0xD);
    sp4 = target_020b3f68(arg1 * 0x14, 0xC0);
    sp0 = (s32) ((arg2 * 0xE) + ((u32) ((arg2 * 0xE) >> 6) >> 0x19)) >> 7;
    target_021e93b8(&sp4, 1, 0x12);
    target_021e93b8(&sp0, 1, 0xC);
    target_01ff89bc((void *) arg3, (arg4 + sp4) - 1, (arg5 + sp0) - 1, 7U);
    target_01ff89bc((void *) arg3, arg4 + sp4, (arg5 + sp0) - 1, 7U);
    target_01ff89bc((void *) arg3, (arg4 + sp4) - 1, arg5 + sp0, 7U);
    target_01ff89bc((void *) arg3, arg4 + sp4, arg5 + sp0, 7U);
}

