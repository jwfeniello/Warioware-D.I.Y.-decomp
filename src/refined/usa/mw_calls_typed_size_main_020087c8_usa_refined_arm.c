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


M2C_UNK target_02002918();
extern M2C_UNK target_020c88a4;
s32 target_02008ac0();

void main_020087c8_usa_refined(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u32 *arg4) {
    u32 var_r4 = arg4;

    if (arg3 != 0) {
        if (arg0 & 0x10) {
            if (arg0 & 4) {
                target_02002918(&target_020c88a4, arg1, arg2 + target_02008ac0(arg0 & ~0x28), arg3, 0x20, var_r4);
                var_r4 = NULL;
            }
            if (arg0 & 8) {
                target_02002918(&target_020c88a4, arg1, arg2 + target_02008ac0(arg0 & ~0x24), arg3, 0x20, var_r4);
                var_r4 = NULL;
            }
        }
        if (arg0 & 0x20) {
            if (arg0 & 4) {
                target_02002918(&target_020c88a4, arg1, arg2 + target_02008ac0(arg0 & ~0x18), arg3, 0x20, var_r4);
                var_r4 = NULL;
            }
            if (arg0 & 8) {
                target_02002918(&target_020c88a4, arg1, arg2 + target_02008ac0(arg0 & ~0x14), arg3, 0x20, var_r4);
            }
        }
    }
}

