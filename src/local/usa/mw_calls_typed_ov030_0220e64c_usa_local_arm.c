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


M2C_UNK target_0220ca8c();
s32 target_020850ec();

u8 ov030_0220e64c_usa_local(void *arg0, u8 arg1) {
    u8 temp_r2;
    u8 var_r1;
    u8 var_r4;

    var_r4 = arg1;
    if (var_r4 == 0x11) {
        return var_r4;
    }
    temp_r2 = M2C_FIELD(arg0, u8 *, 0xD12);
    var_r1 = 0;
    if ((u32) temp_r2 > (u32) var_r1) {
loop_3:
        if (M2C_FIELD((arg0 + (var_r1 * 4)), u8 *, 0x444) != 0) {
            var_r1 += 1;
            if ((u32) var_r1 < (u32) temp_r2) {
                goto loop_3;
            }
        }
    }
    if (var_r4 == 6) {
        if (temp_r2 == var_r1) {
            if (var_r1 == 0) {
                target_0220ca8c(5);
            } else {
                target_0220ca8c(6);
            }
            return 0x11U;
        }
        goto block_17;
    }
    if (temp_r2 == 0) {
        return var_r4;
    }
    if (temp_r2 == var_r1) {
        return var_r4;
    }
    if ((u32) M2C_FIELD((arg0 + (var_r1 * 4)), u8 *, 0x446) < 0x14U) {
        return var_r4;
    }
block_17:
    M2C_FIELD(arg0, u8 *, 0xD13) = var_r1;
    if (target_020850ec() != 1) {
        M2C_FIELD(arg0, u8 *, 0xD0E) = var_r4;
        var_r4 = 7;
    }
    return var_r4;
}

