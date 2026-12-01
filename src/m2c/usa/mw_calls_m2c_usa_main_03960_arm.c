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


 target_02093bcc();
 target_02093be4();
 target_02093c68();
 target_020962ac();
 target_02096350();
 target_02096a60();
extern M2C_UNK target_021d4a04;
extern s32 target_021d4a00;
s32 target_02096ab0();

void main_0209633c_usa_m2c(void) {
    target_02093c68(&target_021d4a04);
}

void main_020962f0_usa_m2c(void) {
    if (target_021d4a00 != 0) {
        return;
    }
    target_021d4a00 = 1;
    target_02093bcc(&target_021d4a04);
    target_02096350();
    target_02096a60();
}

void main_020961f4_usa_m2c(s32 arg0) {
    target_020962ac(0x17, arg0, 0, 0U, 0);
}

void main_02096328_usa_m2c(void) {
    target_02093be4(&target_021d4a04);
}

void main_02096120_usa_m2c(s32 arg0, s32 arg1, u32 arg2) {
    target_020962ac(0x14, arg0, arg1, arg2, 0);
}

void main_02095fd4_usa_m2c(s32 arg0, s32 arg1, u32 arg2, s32 arg3) {
    target_020962ac(0xC, arg0, arg1, arg2, arg3);
}

void main_0209628c_usa_m2c(s32 arg0) {
    target_020962ac(0x16, arg0, 0, 0U, 0);
}

void main_02096264_usa_m2c(s32 arg0, s32 arg1, u32 arg2, s32 arg3, s32 arg4) {
    target_020962ac(7, arg0 | (arg4 << 0x18), arg1, arg2, arg3);
}

void main_02096214_usa_m2c(s32 arg0, s32 arg1, u32 arg2, s32 arg3) {
    target_020962ac(0x19, arg0, arg1, arg2, arg3);
}

void main_0209623c_usa_m2c(s32 arg0, s32 arg1, u32 arg2, s32 arg3) {
    target_020962ac(6, arg0, arg1, arg2, arg3);
}

void main_020960a0_usa_m2c(s32 arg0, s32 arg1, u32 arg2, s32 arg3, s32 arg4) {
    target_020962ac(0x12, arg0, arg1, arg2, target_02096ab0(arg0, arg3, arg4));
}

