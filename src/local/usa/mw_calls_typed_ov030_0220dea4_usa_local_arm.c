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




u8 ov030_0220dea4_usa_local(void *arg0) {
    u8 temp_ip;
    u8 var_r2;
    u8 var_r3;

    temp_ip = M2C_FIELD(arg0, u8 *, 0xD12);
    var_r3 = 0;
    var_r2 = 0;
    if ((u32) temp_ip > (u32) var_r3) {
loop_1:
        if (((u32) (M2C_FIELD((arg0 + (var_r2 * 4)), u8 *, 0x447) << 0x18) >> 0x1F) == 0) {
            var_r3 = var_r2;
        } else {
            var_r2 += 1;
            if ((u32) var_r2 < (u32) temp_ip) {
                goto loop_1;
            }
        }
    }
    return var_r3;
}

