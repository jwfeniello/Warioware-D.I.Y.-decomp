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


 target_02002288();
 target_02002298();
 target_020022b0();
 target_02005f30();
 target_02005f8c();
 target_0200604c();
 target_02011960();
 target_020387d4();
 target_0204d808();
 target_0204e794();
 target_0204f580();
extern M2C_UNK target_020ca010;

void main_0204f580_usa_m2c(void *arg0) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 var_r2;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x10);
    if (temp_r0 != 0) {
        if (M2C_FIELD(arg0, u8 *, 4) != 0) {
            var_r2 = 1;
        } else {
            var_r2 = M2C_FIELD(arg0, s32 *, 0xC);
        }
        target_02011960(temp_r0, M2C_FIELD(arg0, s32 *, 8), var_r2);
    }
    temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x14);
    if (temp_r0_2 != 0) {
        target_02011960(temp_r0_2, M2C_FIELD(arg0, s32 *, 8), M2C_FIELD(arg0, s32 *, 0xC));
    }
    temp_r0_3 = M2C_FIELD(arg0, s32 *, 0x18);
    if (temp_r0_3 == 0) {
        return;
    }
    target_02011960(temp_r0_3, 0, 0);
}

void main_0204d7e4_usa_m2c(void) {
    target_0200604c(&target_020ca010, 0xF);
    target_02005f30(&target_020ca010, 0x154);
}

void main_0204ecfc_usa_m2c(void *arg0) {
    target_020022b0(M2C_FIELD(arg0, s32 *, 0x10));
}

void main_0204d7b4_usa_m2c(void) {
    target_0204e794();
}

void main_0204d7cc_usa_m2c(void) {
    target_02005f8c(&target_020ca010, 0x10);
}

void main_0204d768_usa_m2c(void) {
    target_0204d808();
}

void main_0204ed0c_usa_m2c(void *arg0, void *arg1) {
    target_02002298(M2C_FIELD(arg0, s32 *, 0x10), M2C_FIELD(arg1, u8 *, 0xBC));
}

void main_0204ed20_usa_m2c(void *arg0, void *arg1) {
    target_02002288(M2C_FIELD(arg0, s32 *, 0x10), M2C_FIELD(arg1, u8 *, 0xBC));
}

s32 main_0204f558_usa_m2c(void *arg0, s32 arg1) {
    if ((arg1 >= 0) && (arg1 < 2)) {
        M2C_FIELD(arg0, s32 *, 0xC) = arg1;
        target_0204f580();
    }
    return M2C_FIELD(arg0, s32 *, 0xC);
}

void main_0204eafc_usa_m2c(void) {
    target_020387d4();
}

void main_0204d7c0_usa_m2c(void) {
    target_0204d808();
}

s32 main_0204f530_usa_m2c(void *arg0, s32 arg1) {
    if ((arg1 >= 0) && (arg1 < 3)) {
        M2C_FIELD(arg0, s32 *, 8) = arg1;
        target_0204f580();
    }
    return M2C_FIELD(arg0, s32 *, 8);
}

