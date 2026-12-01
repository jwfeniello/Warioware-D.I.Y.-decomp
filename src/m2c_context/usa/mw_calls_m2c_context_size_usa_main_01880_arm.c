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


 target_0200d78c();
 target_0200d814();

void main_02042e00_usa_context(s32 arg0, u8 arg1, s32 arg2) {
    if (arg1 != 0) {
        target_0200d814(arg1 + 0x24);
        target_0200d78c(arg1 + 0x24, 0U, -1U, 0, 0, 0, (s32) (u8) arg2);
    }
}

