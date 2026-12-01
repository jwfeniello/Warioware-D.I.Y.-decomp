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


 target_01ff87cc();
 target_02005b84();
 target_02005bb0();
 target_02008e20();
 target_021ed604();
 target_021ed7c4();
extern M2C_UNK target_021a0af8;
extern M2C_UNK target_021a0b48;
extern M2C_UNK target_021ee18c;
extern M2C_UNK target_021ee558;
s32 target_021e42cc();

void ov023_021ea210_usa_m2c(void *arg0) {
    s32 var_r1;

    var_r1 = M2C_FIELD(arg0, s32 *, 0x411F8);
    if (var_r1 > 0x3E7) {
        var_r1 = 0x3E7;
    }
    target_021ed604(arg0, var_r1);
}

void ov023_021ea350_usa_m2c(s32 arg0) {
    s32 var_r1;

    if (target_021e42cc() != 0) {
        var_r1 = 0x1E3;
    } else {
        var_r1 = 0x1E4;
    }
    target_02005b84(arg0 + 0x411C8, var_r1);
}

void ov023_021ea37c_usa_m2c(void *arg0) {
    target_021ed7c4(arg0, 0, &target_021ee18c, 6);
}

void ov023_021ea398_usa_m2c(void *arg0, s32 arg1) {
    target_021ed7c4(arg0, arg1 >> 0xC, &target_021ee18c, 6);
}

void ov023_021ea2f8_usa_m2c(s32 arg0) {
    target_01ff87cc(arg0 + 0x428CC, 0x16, 0);
    target_01ff87cc(arg0 + 0x428CC, 0x26, 0);
    target_02008e20(&target_021a0af8, 0);
    target_02008e20(&target_021a0b48, 0);
}

void ov023_021ed554_usa_m2c(s32 arg0) {
    target_02005bb0(arg0 + 0x46060, 0);
}

void ov023_021ea2dc_usa_m2c(void *arg0, s32 arg1) {
    target_021ed7c4(arg0, arg1 >> 0xC, &target_021ee558, 7);
}

