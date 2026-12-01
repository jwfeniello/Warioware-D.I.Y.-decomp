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


 target_020360ac();
 target_021e5cbc();
 target_021e6204();
 target_021e660c();
 target_021e69ec();
s32 target_0220286c();
s32 target_02202b54();
u8 target_021e5a34();

void ov005_021e65dc_usa_m2c(M2C_UNK arg0, M2C_UNK arg1) {
    target_021e660c(arg0, arg1, 0);
}

void ov005_021e65ec_usa_m2c(M2C_UNK arg0, M2C_UNK arg1) {
    target_021e660c(arg0, arg1, 1);
}

void ov005_021e6284_usa_m2c(void *arg0) {
    target_021e6204(arg0, 0);
}

void ov005_021e6294_usa_m2c(void *arg0) {
    target_021e6204(arg0, 1);
}

void ov005_021e59a8_usa_m2c(void *arg0) {
    u8 temp_r5;

    if (target_0220286c() == 0) {
        return;
    }
    if (((u32) (M2C_FIELD(arg0, u8 *, 0x1BC) << 0x1C) >> 0x1F) != 0) {
        temp_r5 = target_021e5a34(M2C_FIELD(arg0, void **, 0x28E7C), 0);
        if (target_02202b54(arg0) == 0) {
            return;
        }
        if ((u32) (temp_r5 - 1) > 1U) {
            return;
        }
        if ((s32) M2C_FIELD(arg0, s32 *, 0x2534) < 0x3C) {
            return;
        }
        target_020360ac(arg0);
        M2C_FIELD(arg0, u8 *, 0x264C) = (u8) (M2C_FIELD(arg0, u8 *, 0x264C) | 0x80);
        return;
    }
    target_021e69ec(arg0);
}

void ov005_021e5d18_usa_m2c(void *arg0, void *arg1) {
    target_021e5cbc(arg0, arg1, 1U);
}

void ov005_021e5d28_usa_m2c(void *arg0, void *arg1) {
    target_021e5cbc(arg0, arg1, 0U);
}

