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


 target_02003a88();
 target_02006248();
 target_02006d1c();
 target_02006f38();
 target_020071f8();
 target_02007580();
 target_020076b4();
 target_0208bf6c();
 target_0208dbbc();
extern M2C_UNK target_0219f920;
extern M2C_UNK target_021a0920;
s32 target_0208dea0();

s32 main_02005fb0_usa_m2c(s32 arg0, s32 arg1, M2C_UNK arg2) {
    if (target_02006248() == 0) {
        return 0;
    }
    target_020076b4(&target_0219f920);
    target_02006248(arg0, arg1);
    target_0208dbbc();
    if (target_0208dea0(arg2, target_02006248(arg0, arg1)) != 0) {
        return 1;
    }
    return 0;
}

void main_0200754c_usa_m2c(void) {
    target_02007580();
}

void main_02006c44_usa_m2c(void *arg0) {
    target_02006d1c(&target_0219f920, M2C_FIELD(arg0, u32 *, 4), M2C_FIELD(arg0, M2C_UNK **, 0), M2C_FIELD(arg0, u32 *, 8));
    M2C_FIELD(&target_021a0920, s8 *, 0xD1) = 0;
}

void main_020075e0_usa_m2c(void *arg0, M2C_UNK arg1) {
    if (M2C_FIELD(arg0, u8 *, 0x10D0) == 0) {
        return;
    }
    target_02003a88(arg1);
}

void main_02006c18_usa_m2c(void *arg0) {
    target_020071f8(&target_0219f920, M2C_FIELD(arg0, u32 *, 4), M2C_FIELD(arg0, M2C_UNK **, 0), M2C_FIELD(arg0, u32 *, 8));
    M2C_FIELD(&target_021a0920, s8 *, 0xD1) = 0;
}

s32 main_02007558_usa_m2c(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x10D0) == 0) {
        return 1;
    }
    if (M2C_FIELD(arg0, u8 *, 0x10D1) == 0) {
        return 1;
    }
    return 0;
}

void main_02006c70_usa_m2c(void *arg0) {
    target_02006f38(&target_0219f920, M2C_FIELD(arg0, u32 *, 4), M2C_FIELD(arg0, u32 *, 8));
    M2C_FIELD(&target_021a0920, s8 *, 0xD1) = 0;
}

void main_0200620c_usa_m2c(void *arg0, s32 arg1, s32 arg2) {
    if (arg1 < 0) {
        return;
    }
    if (arg1 > 0x7F) {
        return;
    }
    if (arg2 != 0) {
        M2C_FIELD(arg0, s32 *, 0xD50DC) = arg1;
    }
    target_0208bf6c(arg1);
}

