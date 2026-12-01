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


 target_01ff82f0();
 target_01ff8398();
 target_0200274c();
 target_0200c390();
 target_02034e08();
 target_02035678();
 target_02035e20();
extern M2C_UNK target_020c975c;
extern M2C_UNK target_021a2760;

void main_02034c40_usa_m2c(void) {
    target_02034e08();
}

void main_020348c4_usa_m2c(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s8 *, 0x18) = 0;
    if ((s32) M2C_FIELD(arg0, s32 *, 0x10) >= 0x7800) {
        M2C_FIELD(arg0, s8 *, 0x18) = 1;
        M2C_FIELD(arg0, s32 *, 0xC) = (s32) (M2C_FIELD(arg0, s32 *, 0xC) + 1);
        M2C_FIELD(arg0, s32 *, 0x10) = (s32) (M2C_FIELD(arg0, s32 *, 0x10) - 0x7800);
        if (!(M2C_FIELD(arg0, s32 *, 0xC) & 1)) {
            M2C_FIELD(arg0, s32 *, 0) = (s32) M2C_FIELD(arg0, s32 *, 4);
        }
    }
    if ((arg1 < 0) && ((s32) M2C_FIELD(arg0, s32 *, 0x10) < 0)) {
        M2C_FIELD(arg0, s8 *, 0x18) = 1;
        M2C_FIELD(arg0, s32 *, 0xC) = (s32) (M2C_FIELD(arg0, s32 *, 0xC) - 1);
        M2C_FIELD(arg0, s32 *, 0x10) = (s32) (M2C_FIELD(arg0, s32 *, 0x10) + 0x7800);
        if (M2C_FIELD(arg0, s32 *, 0xC) & 1) {
            M2C_FIELD(arg0, s32 *, 0) = (s32) M2C_FIELD(arg0, s32 *, 4);
        }
    }
    M2C_FIELD(arg0, s32 *, 0x14) = (s32) (M2C_FIELD(arg0, s32 *, 0x14) + arg1);
    M2C_FIELD(arg0, s32 *, 0x10) = (s32) (M2C_FIELD(arg0, s32 *, 0x10) + arg1);
}

void main_02034dec_usa_m2c(s32 *arg0, s32 arg1, s32 arg2) {
    if ((s32) *arg0 < arg1) {
        *arg0 = arg1;
    }
    if ((s32) *arg0 > arg2) {
        *arg0 = arg2;
    }
}

void main_02034e08_usa_m2c(void *arg0) {
    target_0200c390(&target_021a2760, 0x19);
    if (M2C_FIELD(arg0, s32 *, 0xDC) != -1) {
        target_0200c390(&target_021a2760);
    }
    M2C_FIELD(arg0, s32 *, 0xDC) = -1;
    if (M2C_FIELD(arg0, s32 *, 4) != 0) {
        target_0200274c();
        M2C_FIELD(arg0, s32 *, 4) = 0;
    }
    M2C_FIELD(arg0, s32 *, 0xCC) = 0;
    M2C_FIELD(arg0, s32 *, 0xD0) = -1;
    M2C_FIELD(arg0, s32 *, 0xD4) = 0;
    M2C_FIELD(arg0, s32 *, 0xD8) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(&target_020c975c, s8 *, 0x78) = 1;
}

void main_02034c4c_usa_m2c(void) {
    target_02034e08();
}

void main_02035d60_usa_m2c(void *arg0, u32 arg1) {
    switch (arg1) {
    default:
        break;
    case 0:
        target_01ff82f0(arg0, 8, 8);
        target_02035e20(arg0, 0x18, 0x28, 0x18, 0x28);
        break;
    case 1:
        target_01ff82f0(arg0, 8, 8);
        target_02035e20(arg0, 0x10, 0x30, 0x10, 0x30);
        break;
    case 2:
        target_01ff82f0(arg0, 8, 8);
        target_02035e20(arg0, 8, 0x38, 8, 0x38);
        break;
    case 3:
        target_01ff82f0(arg0, 8, 8);
        break;
    }
    target_01ff8398(arg0, 0);
}

void main_0203566c_usa_m2c(void) {
    target_02035678();
}

s32 main_02034e88_usa_m2c(void *arg0) {
    s32 temp_r1;
    s32 var_r2;
    s32 var_r3;

    temp_r1 = M2C_FIELD(arg0, s32 *, 8);
    var_r2 = 1;
    var_r3 = 1;
    if ((temp_r1 != 0) && (temp_r1 != 0x4A)) {
        var_r3 = 0;
    }
    if ((var_r3 == 0) && ((s32) M2C_FIELD(arg0, s32 *, 0xD4) < (s32) M2C_FIELD(arg0, s32 *, 0xD8))) {
        var_r2 = 0;
    }
    return var_r2;
}

