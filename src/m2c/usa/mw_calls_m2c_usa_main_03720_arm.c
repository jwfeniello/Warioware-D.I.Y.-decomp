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


 target_02094f6c();
 target_0209505c();
 target_020954f0();
 target_02095540();
extern s32 target_020c7cac;
extern s32 target_021d45bc;
s32 target_02090c48();
s32 target_02090c80();
s32 target_02090ca8();
s32 target_02090f70();
s32 target_02090f90();
s32 target_02090fc4();
s32 target_02090fe4();
s32 target_020910dc();
s32 target_020911d4();
s32 target_02091208();
s32 target_02091228();
s32 target_0209125c();
s32 target_0209127c();
s32 target_020912cc();

void main_02091d24_usa_m2c(s32 arg0, s32 arg1, u32 arg2) {
    s32 temp_ip;

    temp_ip = target_02091208();
    if ((target_020c7cac != -1) && (arg2 > 0x30U)) {
        target_02094f6c(target_020c7cac, arg0, temp_ip + arg1, arg2);
        return;
    }
    target_02095540(arg0, temp_ip + arg1, arg2);
}

void main_02091c64_usa_m2c(M2C_UNK arg0, s32 arg1, u32 arg2) {
    s32 temp_ip;

    temp_ip = target_020910dc();
    if ((target_020c7cac != -1) && (arg2 > 0x1CU)) {
        target_0209505c(target_020c7cac, arg0, temp_ip + arg1, arg2);
        return;
    }
    target_020954f0(arg0, temp_ip + arg1, arg2);
}

void main_02091cc4_usa_m2c(s32 arg0, s32 arg1, u32 arg2) {
    s32 temp_ip;

    temp_ip = target_020911d4();
    if ((target_020c7cac != -1) && (arg2 > 0x30U)) {
        target_02094f6c(target_020c7cac, arg0, temp_ip + arg1, arg2);
        return;
    }
    target_02095540(arg0, temp_ip + arg1, arg2);
}

void main_0209205c_usa_m2c(void) {
    s32 temp_r0;

    temp_r0 = target_02090c48();
    M2C_FIELD(&target_021d45bc, s32 *, 8) = temp_r0;
    switch (temp_r0) {
    case 0x0:
        return;
    case 0x40:
        M2C_FIELD(&target_021d45bc, s32 *, 4) = 0x06894000;
        return;
    case 0x20:
        M2C_FIELD(&target_021d45bc, s32 *, 4) = 0x06890000;
        return;
    }
}

void main_02091d84_usa_m2c(s32 arg0, s32 arg1, u32 arg2) {
    s32 temp_ip;

    temp_ip = target_02091228();
    if ((target_020c7cac != -1) && (arg2 > 0x30U)) {
        target_02094f6c(target_020c7cac, arg0, temp_ip + arg1, arg2);
        return;
    }
    target_02095540(arg0, temp_ip + arg1, arg2);
}

void main_02091c04_usa_m2c(M2C_UNK arg0, s32 arg1, u32 arg2) {
    s32 temp_ip;

    temp_ip = target_02090fe4();
    if ((target_020c7cac != -1) && (arg2 > 0x1CU)) {
        target_0209505c(target_020c7cac, arg0, temp_ip + arg1, arg2);
        return;
    }
    target_020954f0(arg0, temp_ip + arg1, arg2);
}

void main_02091b44_usa_m2c(M2C_UNK arg0, s32 arg1, u32 arg2) {
    s32 temp_ip;

    temp_ip = target_02090f90();
    if ((target_020c7cac != -1) && (arg2 > 0x1CU)) {
        target_0209505c(target_020c7cac, arg0, temp_ip + arg1, arg2);
        return;
    }
    target_020954f0(arg0, temp_ip + arg1, arg2);
}

void main_02091ae4_usa_m2c(M2C_UNK arg0, s32 arg1, u32 arg2) {
    s32 temp_ip;

    temp_ip = target_02090f70();
    if ((target_020c7cac != -1) && (arg2 > 0x1CU)) {
        target_0209505c(target_020c7cac, arg0, temp_ip + arg1, arg2);
        return;
    }
    target_020954f0(arg0, temp_ip + arg1, arg2);
}

void main_02091de4_usa_m2c(s32 arg0, s32 arg1, u32 arg2) {
    s32 temp_ip;

    temp_ip = target_0209125c();
    if ((target_020c7cac != -1) && (arg2 > 0x30U)) {
        target_02094f6c(target_020c7cac, arg0, temp_ip + arg1, arg2);
        return;
    }
    target_02095540(arg0, temp_ip + arg1, arg2);
}

void main_02091ea4_usa_m2c(s32 arg0, s32 arg1, u32 arg2) {
    s32 temp_ip;

    temp_ip = target_020912cc();
    if ((target_020c7cac != -1) && (arg2 > 0x30U)) {
        target_02094f6c(target_020c7cac, arg0, temp_ip + arg1, arg2);
        return;
    }
    target_02095540(arg0, temp_ip + arg1, arg2);
}

void main_02091e44_usa_m2c(s32 arg0, s32 arg1, u32 arg2) {
    s32 temp_ip;

    temp_ip = target_0209127c();
    if ((target_020c7cac != -1) && (arg2 > 0x30U)) {
        target_02094f6c(target_020c7cac, arg0, temp_ip + arg1, arg2);
        return;
    }
    target_02095540(arg0, temp_ip + arg1, arg2);
}

void main_02091670_usa_m2c(s32 arg0, s32 arg1, s16 arg2, s32 arg3, s32 arg4) {
    s32 var_r1;

    var_r1 = arg0 | (arg1 << 0x10) | (arg3 << 0x18);
    if (arg4 != 0) {
        var_r1 |= 0x8000;
    }
    M2C_FIELD((void *)0x04000350, s32 *, 0) = var_r1;
    M2C_FIELD((void *)0x04000350, s16 *, 4) = arg2;
}

void main_02092154_usa_m2c(void) {
    target_021d45bc = target_02090c80();
}

void main_02091ba4_usa_m2c(M2C_UNK arg0, s32 arg1, u32 arg2) {
    s32 temp_ip;

    temp_ip = target_02090fc4();
    if ((target_020c7cac != -1) && (arg2 > 0x1CU)) {
        target_0209505c(target_020c7cac, arg0, temp_ip + arg1, arg2);
        return;
    }
    target_020954f0(arg0, temp_ip + arg1, arg2);
}

void main_02092210_usa_m2c(void) {
    M2C_FIELD(&target_021d45bc, s32 *, 0x18) = target_02090ca8();
}

