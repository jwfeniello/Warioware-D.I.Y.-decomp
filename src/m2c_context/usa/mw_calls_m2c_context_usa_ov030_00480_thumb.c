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


extern M2C_UNK (*target_02253f8c)(s32);
extern s32 (*target_02253f80)(s32);

s32 ov030_02224de0_usa_context(s32 arg0, s32 arg1) {
    if (arg1 > 0) {
        return target_02253f80(arg1);
    }
    return 0;
}

void ov030_02224df8_usa_context(s32 arg0, s32 arg1) {
    target_02253f8c(arg1);
}

