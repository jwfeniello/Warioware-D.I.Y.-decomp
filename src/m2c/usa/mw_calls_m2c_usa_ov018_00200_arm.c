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


 target_0200ea20();
 target_0200ee2c();
 target_02039814();
 target_0203984c();
 target_021f1d08();
 target_021f4d60();
 target_021f4dac();
 target_021f4df8();
 target_021f7428();
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_021a2760;
extern u8 target_021a2b75;
s32 target_0200c3cc();

void ov018_021f3264_usa_m2c(void *arg0) {
    target_021f7428(arg0, 1);
}

void ov018_021f305c_usa_m2c(void *arg0) {
    target_021f4d60(arg0, (u8) M2C_FIELD(arg0, s32 *, 0x209EC));
    target_021f1d08(arg0);
    target_02039814(arg0, target_0200c3cc(&target_021a2760, 0x130053));
}

void ov018_021f31c8_usa_m2c(void *arg0) {
    target_021f4dac(arg0, (u8) M2C_FIELD(arg0, s32 *, 0x209EC));
    target_021f1d08(arg0);
    target_02039814(arg0, target_0200c3cc(&target_021a2760, 0x130006));
}

void ov018_021f02ac_usa_m2c(s32 arg0) {
    target_0200ea20(arg0 + 0xE594, 1);
    M2C_FIELD(&target_020c94f4, s32 *, 0x10) = 0x17;
    target_0200ee2c(arg0 + 0xC84, 1);
    target_0200ea20(arg0 + 0xC724, 1);
    target_0200ee2c(arg0 + 0xC894, 1);
    if (target_021a2b75 == 0) {
        return;
    }
    target_0200ea20(arg0 + 0xC124, 1);
}

void ov018_021f32dc_usa_m2c(void *arg0) {
    target_021f7428(arg0, 1);
}

void ov018_021f2eb8_usa_m2c(void *arg0) {
    target_0203984c();
    target_021f4df8(arg0, (u8) M2C_FIELD(arg0, s32 *, 0x209EC));
    target_021f1d08(arg0);
    if (M2C_FIELD(arg0, s32 *, 0x209EC) == 4) {
        target_02039814(arg0, target_0200c3cc(&target_021a2760, 0x130041));
        return;
    }
    target_02039814(arg0, target_0200c3cc(&target_021a2760, 0x130040));
}

