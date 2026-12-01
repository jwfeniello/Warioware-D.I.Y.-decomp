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


 target_02094f6c();
 target_02095540();
extern s32 target_020c7cac;

void main_020919dc_usa_context(s32 arg0, s32 arg1, u32 arg2) {
    if ((target_020c7cac != -1) && (arg2 > 0x30U)) {
        target_02094f6c(target_020c7cac, arg0, arg1 + 0x07000400, arg2);
        return;
    }
    target_02095540((s32 *) arg0, arg1 + 0x07000400, (s32) arg2);
}

void main_02091988_usa_context(s32 arg0, s32 arg1, u32 arg2) {
    if ((target_020c7cac != -1) && (arg2 > 0x30U)) {
        target_02094f6c(target_020c7cac, arg0, arg1 + 0x07000000, arg2);
        return;
    }
    target_02095540((s32 *) arg0, arg1 + 0x07000000, (s32) arg2);
}

