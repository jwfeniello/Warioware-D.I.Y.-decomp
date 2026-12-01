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


 target_0202b2c0();
 target_0202b670();
 target_0202d760();
 target_0202d778();
 target_0202d79c();
 target_0202d8d8();
 target_0202da58();
 target_020308a0();
extern M2C_UNK target_021a2d24;
extern M2C_UNK target_021a4d24;
extern M2C_UNK target_021cad24;
s32 target_0202a350();
s32 target_0202d410();

void main_0202bddc_usa_m2c(s32 arg0, s32 *arg1, s32 arg2, u32 arg3, s32 arg4) {
    target_0202d760(arg1);
    target_0202b670(arg0, arg1, arg2, arg3, arg4, target_0202a350(arg0, arg2, arg3, arg4), 1, 0x100, 0, arg0);
    target_0202d8d8(arg1);
    target_0202da58(arg1);
}

void main_0202b3e8_usa_m2c(void) {
    M2C_FIELD(&target_021a2d24, s32 *, 0x6C8) = (s32) (M2C_FIELD(&target_021a2d24, s32 *, 0x6C8) + 1);
    M2C_FIELD(&target_021a4d24, s32 *, 0xCBC) = (s32) (M2C_FIELD(&target_021a4d24, s32 *, 0xCBC) + 1);
    target_020308a0(M2C_FIELD(&target_021cad24, s32 *, 0xB2C));
}

void main_0202b1a4_usa_m2c(void) {
    target_0202b2c0();
}

void main_0202be60_usa_m2c(s32 arg0, s32 *arg1, s32 arg2, u32 arg3, s32 arg4) {
    s32 temp_r7;

    target_0202d778(arg1, arg2);
    temp_r7 = target_0202a350(arg0, arg2, arg3, arg4);
    target_0202b670(arg0, arg1, arg2, arg3, arg4, temp_r7, 1, target_0202d410(arg2), 0, arg0);
    target_0202d79c(arg1, arg2, 0);
    target_0202da58(arg1);
}

u16 main_0202a6a0_usa_m2c(s32 arg0, s32 arg1, s32 arg2) {
    if ((arg2 < 0) || (arg2 >= 0x5A)) {
        return 0U;
    }
    return M2C_FIELD(((arg1 * 0xB4) + arg0 + (arg2 * 2)), u16 *, 0x2866);
}

void main_0202bd54_usa_m2c(s32 arg0, s32 *arg1, s32 arg2, u32 arg3, s32 arg4, s32 arg5) {
    target_0202d760(arg1);
    target_0202b670(arg0, arg1, arg2, arg3, arg4, target_0202a350(arg5, arg2, arg3, arg4), 1, 0x100, 0, arg5);
    target_0202d8d8(arg1);
    target_0202da58(arg1);
}

