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


 target_02007a6c();
 target_02007f28();

void main_02007a58_usa_context(s32 arg0, s32 arg1, s32 arg2) {
    target_02007a6c((void *) arg0, (s32 *) arg1, arg2, 0, 0U);
}

void main_02007f08_usa_context(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    target_02007f28((void *) arg0, arg1, (s32 *) arg2, arg3, 0, 0U);
}

