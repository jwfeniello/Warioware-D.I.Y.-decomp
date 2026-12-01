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


 target_020990d8();
 target_0209d464();
 target_0209d480();
 target_0209da1c();
extern s32 target_02098fe8();
extern s32 target_021d65f8;
extern s32 target_021d65fc;

void main_02098a70_usa_context(s32 arg0) {
    if (target_021d65f8 != 0) {
        return;
    }
    target_021d65f8 = 1;
    target_020990d8(arg0);
}

s32 main_0209900c_usa_context(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    target_0209da1c(M2C_FIELD(&target_021d65fc, s32 *, 4), arg2, arg1, arg3, target_02098fe8, arg0, 1);
    return 6;
}

s32 main_0209905c_usa_context(s32 arg0, s32 arg1) {
    switch (arg1) {
    case 9:
        target_0209d464((s32) (u16) target_021d65fc);
        return 0;
    case 10:
        target_0209d480((s32) (u16) target_021d65fc);
        return 0;
    case 1:
        return 4;
    default:
        return 8;
    }
}

