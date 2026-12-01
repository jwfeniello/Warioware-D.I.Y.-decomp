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


 target_0206e8f8();
extern s32 target_0206e43c();
extern s32 target_0206e598();

s32 main_0206c43c_usa_context(void *arg0, s32 arg1) {
    if (((u32) (arg1 - M2C_FIELD(arg0, s32 *, 0x88)) > 0x7530U) && (target_0206e43c(arg0) == 0)) {
        return 0;
    }
    return 1;
}

s32 main_0206c400_usa_context(void *arg0, s32 arg1) {
    if (M2C_FIELD(arg0, s32 *, 0x90) == 0) {
        return 1;
    }
    if (((u32) (arg1 - M2C_FIELD(arg0, s32 *, 0x94)) > 0x64U) && (target_0206e598(arg0) == 0)) {
        return 0;
    }
    return 1;
}

void main_0206c608_usa_context(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    target_0206e8f8((void **) arg0, (s8 *) arg1, arg2, arg3, arg4, 0);
}

