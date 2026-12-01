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


 target_0207a6cc();
 target_0207a780();

void ov030_02224ec0_usa_context(s8 *arg0, s32 *arg1, s32 arg2, s32 arg3, s8 *arg4, s32 *arg5) {
    *arg4 = (s8) *arg5;
    target_0207a6cc((s32) arg0, (s32) arg1, arg2, arg3, arg4);
}

void ov030_02224f28_usa_context(s8 *arg0, s32 arg1, s32 arg2, s32 arg3, s8 *arg4, s32 arg5) {
    *arg4 = (s8) arg5;
    target_0207a780((s32) arg0, arg1, arg2, arg3, arg4);
}

