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


 target_02005b84();
 target_02005bb0();
 target_02008fac();
 target_0200a90c();
 target_0200ea20();
extern M2C_UNK target_021a0af8;
extern M2C_UNK target_021a0b48;
s32 target_021e42cc();

void ov025_021ed8c4_usa_m2c(s32 arg0, s32 arg1) {
    s32 temp_r5;

    temp_r5 = arg1 >> 0xC;
    if (temp_r5 >= 6) {
        target_02008fac(&target_021a0af8, 0, arg0 + 0x4286C);
        target_02008fac(&target_021a0b48, 0, arg0 + 0x42880);
    } else {
        target_02008fac(&target_021a0af8, 0, arg0 + 0x427CC);
        target_02008fac(&target_021a0b48, 0, arg0 + 0x427E0);
    }
    if (temp_r5 < 0x15) {
        return;
    }
    target_0200ea20(arg0 + 0x438DC, 1);
    target_0200a90c(arg0 + 0x439A4);
}

void ov025_021eb13c_usa_m2c(s32 arg0) {
    s32 var_r1;

    if (target_021e42cc() != 0) {
        var_r1 = 0x1F0;
    } else {
        var_r1 = 0x1F1;
    }
    target_02005b84(arg0 + 0x411C8, var_r1);
}

void ov025_021ef520_usa_m2c(s32 arg0) {
    target_02005bb0(arg0 + 0x44FF0, 0);
}

