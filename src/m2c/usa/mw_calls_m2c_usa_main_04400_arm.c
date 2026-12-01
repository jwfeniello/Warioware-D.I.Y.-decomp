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


 target_02093be4();
 target_02093c68();
 target_020a6200();
 target_020a627c();
 target_020b37dc();
extern M2C_UNK target_021d4680;
extern M2C_UNK target_021dddc8;
extern s32 target_020c8108;
extern s32 target_021ddd80;
extern s32 target_021ddda4;
s32 target_02093d00();
s32 target_020b6888();

u8 main_020a6338_usa_m2c(M2C_UNK arg0, M2C_UNK arg1, M2C_UNK arg2) {
    u8 sp0;

    sp0 = 0;
    target_020a6200(arg0, &sp0, arg1, arg2);
    return sp0;
}

s32 main_020a6724_usa_m2c(s8 *arg0) {
    s32 var_r2;

    var_r2 = 0;
    if (*arg0 != 0) {
        do {
            var_r2 += 1;
        } while (*(arg0 + var_r2) != 0);
    }
    return var_r2;
}

s32 main_020a78f4_usa_m2c(M2C_UNK arg0) {
    s32 temp_r0;
    s32 temp_r4;

    if (target_02093d00(&target_021dddc8) == 0) {
        target_021ddd80 = M2C_FIELD(M2C_FIELD(&target_021d4680, void **, 4), s32 *, 0x6C);
        target_021ddda4 = 1;
    } else if (target_021ddd80 == M2C_FIELD(M2C_FIELD(&target_021d4680, void **, 4), s32 *, 0x6C)) {
        target_021ddda4 += 1;
    } else {
        target_02093be4(&target_021dddc8);
        target_021ddd80 = M2C_FIELD(M2C_FIELD(&target_021d4680, void **, 4), s32 *, 0x6C);
        target_021ddda4 = 1;
    }
    temp_r4 = target_020b6888(arg0);
    temp_r0 = target_021ddda4 - 1;
    target_021ddda4 = temp_r0;
    if (temp_r0 == 0) {
        target_02093c68(&target_021dddc8);
    }
    return temp_r4;
}

u16 main_020a6360_usa_m2c(M2C_UNK arg0, M2C_UNK arg1, M2C_UNK arg2) {
    u16 sp0;

    sp0 = 0;
    target_020a627c(arg0, &sp0, arg1, arg2);
    return sp0;
}

void main_020a7b3c_usa_m2c(void) {
    target_020b37dc(target_020c8108);
}

s32 main_020a67e0_usa_m2c(s8 arg0) {
    s32 var_r0;
    u32 temp_r3;

    temp_r3 = arg0 - 9;
    var_r0 = 0;
    if (temp_r3 > 0x17U) {
        return 0;
    }
    if (0x80001F & (1 << temp_r3)) {
        var_r0 = 1;
    }
    return var_r0;
}

