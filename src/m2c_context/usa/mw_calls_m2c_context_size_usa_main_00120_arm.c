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


 target_02003314();
extern M2C_UNK target_020c94a8;
extern s32 target_02003378();

s32 main_020033c8_usa_context(s32 arg0) {
    s32 var_r0;

    if (M2C_FIELD(&target_020c94a8, s32 *, 0x3C) == 0) {
        if (target_02003378((u32) arg0) == 0) {
            M2C_FIELD(&target_020c94a8, s32 *, 0x28) = 0x83;
            var_r0 = 0;
        } else {
            var_r0 = 1;
        }
        return var_r0;
    }
    target_02003314();
    M2C_FIELD(&target_020c94a8, s32 *, 0x28) = 0x82;
    return 0;
}

