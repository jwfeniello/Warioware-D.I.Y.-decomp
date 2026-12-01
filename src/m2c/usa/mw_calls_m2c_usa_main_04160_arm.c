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


 target_02094bdc();
 target_02094ec0();
 target_02097058();
 target_02097164();
 target_0209ccf0();
 target_0209cd48();
extern M2C_UNK target_021d66f8;
extern s32 target_0209c518();
extern s32 target_0209c5c0();
extern s32 target_0209c66c();
extern s32 target_0209d3a4();
s32 target_020971b0();
s32 target_020971d4();
s32 target_0209bb10();
s32 target_0209c234();
s32 target_0209c254();
void target_0209c720();
void target_0209cce0();

s32 main_0209c6e8_usa_m2c(s32 arg0, s32 arg1) {
    s32 temp_r0;

    temp_r0 = target_0209c66c(arg0, arg1, target_0209cce0, 0);
    M2C_FIELD(&target_021d66f8, s32 *, 0x2C) = temp_r0;
    if (temp_r0 == 0) {
        target_0209ccf0();
    }
    return M2C_FIELD(&target_021d66f8, s32 *, 0x2C);
}

void main_0209cd28_usa_m2c(void) {
    target_0209cd48(0x12);
}

void main_0209cd38_usa_m2c(void) {
    target_0209cd48(0x27);
}

void main_0209c420_usa_m2c(void) {
    target_02094bdc(0x360000);
    if (target_0209c254() == 1) {
        return;
    }
    if (target_0209bb10(2, 0) != 0) {
        do {
            target_02094bdc(0xA3A47);
        } while (target_0209bb10(2, 0) != 0);
    }
    if (target_0209c234(1) != 0) {
        return;
    }
    do {
        target_02094bdc(0xA);
    } while (target_0209c234(1) == 0);
}

s32 main_0209cd48_usa_m2c(s32 arg0) {
    if (target_020971d4(5, (arg0 << 8) & 0x7F00, 0) >= 0) {
        return 1;
    }
    return 0;
}

s32 main_0209c634_usa_m2c(s32 arg0) {
    s32 temp_r0;

    temp_r0 = target_0209c5c0(arg0, target_0209cce0, 0);
    M2C_FIELD(&target_021d66f8, s32 *, 0x2C) = temp_r0;
    if (temp_r0 == 0) {
        target_0209ccf0();
    }
    return M2C_FIELD(&target_021d66f8, s32 *, 0x2C);
}

void main_0209cd08_usa_m2c(void) {
    target_0209cd48(0x10);
}

void main_0209d3b4_usa_m2c(void) {
    if (target_0209d3a4() != 0) {
        return;
    }
    target_02094ec0();
}

void main_0209cd18_usa_m2c(void) {
    target_0209cd48(0x11);
}

void main_0209cce0_usa_m2c(s32 arg0) {
    M2C_FIELD(&target_021d66f8, s32 *, 0x2C) = arg0;
}

void main_0209c4ac_usa_m2c(void) {
    if (M2C_FIELD(&target_021d66f8, u16 *, 0) != 0) {
        return;
    }
    M2C_FIELD(&target_021d66f8, u16 *, 0) = 1U;
    M2C_FIELD(&target_021d66f8, s32 *, 0xC) = 0;
    M2C_FIELD(&target_021d66f8, s32 *, 0x10) = 0;
    M2C_FIELD(&target_021d66f8, s32 *, 0x28) = 0;
    M2C_FIELD(&target_021d66f8, s32 *, 0x14) = 0;
    M2C_FIELD(&target_021d66f8, s32 *, 0x18) = 0;
    target_02097058();
    do {

    } while (target_020971b0(5, 1) == 0);
    target_02097164(5, target_0209c720);
}

s32 main_0209c588_usa_m2c(s32 arg0) {
    s32 temp_r0;

    temp_r0 = target_0209c518(arg0, target_0209cce0, 0);
    M2C_FIELD(&target_021d66f8, s32 *, 0x2C) = temp_r0;
    if (temp_r0 == 0) {
        target_0209ccf0();
    }
    return M2C_FIELD(&target_021d66f8, s32 *, 0x2C);
}

