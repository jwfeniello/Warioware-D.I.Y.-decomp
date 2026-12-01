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


 target_0200136c();
 target_02002288();
 target_020022b0();
 target_02008e20();
 target_02009380();
 target_0202e7c0();
 target_020376c4();
extern M2C_UNK target_0219f010;
extern M2C_UNK target_021a0ad0;
extern M2C_UNK target_021a0b0c;
extern M2C_UNK target_021a2760;
extern M2C_UNK target_021a5d24;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021ef1d0;
extern M2C_UNK target_021ef368;
extern M2C_UNK target_021ef378;
extern M2C_UNK target_021ef388;
extern s32 target_021a2c90;
extern s32 target_021a2c98;
extern s32 target_021a2ca0;
extern s32 target_021a2ca8;
extern s8 target_020c0b54;
s32 target_0200c3cc();
s32 target_02030f94();

void ov012_021e6fc8_usa_m2c(void *arg0) {
    target_02002288(M2C_FIELD(arg0, s32 *, 0x10), 0x1C);
    target_021a2c90 = 0;
    target_021a2ca0 = 0;
    target_020c0b54 = 1;
    M2C_FIELD(&target_0219f010, s8 *, 0xD3) = 0;
}

void ov012_021e6b58_usa_m2c(void *arg0) {
    target_020022b0(M2C_FIELD(arg0, s32 *, 0x10));
    M2C_FIELD(&target_0219f010, s8 *, 0xD3) = 0;
    target_0202e7c0(&target_021a5d24);
}

void ov012_021e7ae0_usa_m2c(void *arg0) {
    s16 temp_r0;

    target_0200136c(&target_021ef1d0);
    temp_r0 = M2C_FIELD(arg0, s16 *, 0x296A);
    switch (temp_r0) {
    case 0:
        target_02009380(&target_021a0ad0, &target_021ef368, 0, 0);
        break;
    case 2:
        target_02009380(&target_021a0ad0, &target_021ef378, 0, 0);
        break;
    case 3:
        target_02009380(&target_021a0ad0, &target_021ef388, 0, 0);
        break;
    }
    target_02008e20(&target_021a0b0c, 0);
}

void ov012_021e7484_usa_m2c(s32 arg0) {
    s32 var_r1;

    if (target_021a2ca8 == 0) {
        return;
    }
    var_r1 = target_02030f94(M2C_FIELD(&target_021cad24, s32 *, 0xB2C), target_021a2c98);
    if (var_r1 == 0) {
        var_r1 = target_0200c3cc(&target_021a2760, 0x24);
    }
    target_020376c4(arg0 + 0xCEEC, var_r1, 0xE);
}

