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


 target_0207ac30();
 target_020936b0();
 target_02094b6c();
 target_02094b80();
 target_02094c8c();
 target_02095540();
 target_0209561c();
 target_020956d8();
 target_022263e1();
extern M2C_UNK target_02225cad;
extern s32 target_0222614d();
extern s32 target_022263a9();
extern s32 target_022541b4;
extern s8 target_02254130;
extern void (*target_022541b0)(s32, s32);
s32 target_02084af0();
s32 target_02084c60();
s32 target_02084e64();
s32 target_02085190();
s32 target_02085394();
s32 target_02225fb9();

s32 ov030_02226260_usa_m2c(void (*arg0)(s32, s32), s32 arg1, s32 arg2) {
    s32 sp0;
    s32 temp_r0;
    s32 temp_r4;
    s32 temp_r6;
    s32 temp_r6_2;

    sp0 = arg2;
    temp_r4 = target_02094b6c();
    temp_r0 = (arg1 + 0x63) & ~3;
    M2C_FIELD(&target_02254130, s32 *, 0x28) = arg1;
    M2C_FIELD(&target_02254130, s32 *, 8) = temp_r0;
    temp_r6 = (temp_r0 + 0x2F) & ~0x1F;
    M2C_FIELD(&target_02254130, s32 *, 0x3C) = temp_r6;
    temp_r6_2 = (temp_r6 + 0x231F) & ~0x1F;
    M2C_FIELD(&target_02254130, s32 *, 0x4C) = temp_r6_2;
    M2C_FIELD(temp_r0, s32 *, 4) = (s32) ((temp_r6_2 + 0xDF) & ~0x1F);
    M2C_FIELD(M2C_FIELD(&target_02254130, s32 *, 8), s32 *, 8) = (s32) ((arg1 + sp0) - M2C_FIELD(M2C_FIELD(&target_02254130, s32 *, 8), s32 *, 4));
    M2C_FIELD(M2C_FIELD(&target_02254130, s32 *, 8), s32 *, 0xC) = 0;
    M2C_FIELD(M2C_FIELD(&target_02254130, s32 *, 8), s32 *, 0) = 3;
    target_022541b0 = arg0;
    if (M2C_FIELD(&target_02254130, s32 *, 0x2C) == 0) {
        if (target_02084af0(M2C_FIELD(&target_02254130, s32 *, 0x3C), 0x2300) != 0) {
            target_02094b80(temp_r4);
            return 0;
        }
        M2C_FIELD(&target_02254130, s32 *, 0x2C) = 1;
        goto block_4;
    }
block_4:
    if (M2C_FIELD(&target_02254130, s32 *, 0x2C) == 1) {
        if (target_02084c60(M2C_FIELD(&target_02254130, s32 *, 8), &target_02225cad) != 3) {
            target_02094b80(temp_r4);
            return 0;
        }
        M2C_FIELD(&target_02254130, s32 *, 0x2C) = 4;
        target_02094b80(temp_r4);
        return 1;
    }
    target_02094b80(temp_r4);
    return 0;
}

void ov030_0222663c_usa_m2c(void) {
    s32 var_r0;
    s32 var_r5;

    var_r5 = 1;
    if (M2C_FIELD(&target_02254130, s32 *, 0x20) != 0) {
        if (target_0222614d() != 0) {
            do {
                target_020936b0(0xA);
                var_r0 = target_022263a9();
                if (var_r0 != 0) {
                    do {
                        switch (var_r0) {
                        case 4:
                        case 5:
                            break;
                        case 14:
                            var_r5 = 0;
                            break;
                        default:
                            var_r5 = 0;
                            break;
                        }
                        var_r0 = target_022263a9();
                    } while (var_r0 != 0);
                }
            } while (var_r5 != 0);
        }
        M2C_FIELD(&target_02254130, s32 *, 0x20) = 0;
    }
    if (M2C_FIELD(&target_02254130, s32 *, 0x24) != 0) {
        M2C_FIELD(&target_02254130, s32 *, 0x24) = 0;
        target_0207ac30();
    }
}

s32 ov030_022261dc_usa_m2c(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_r4;

    temp_r4 = target_02094b6c();
    M2C_FIELD(&target_02254130, s32 *, 0x58) = arg2;
    if (arg1 != 0) {
        target_020956d8(arg1, M2C_FIELD(&target_02254130, u8 **, 0x28), 0x60);
    } else {
        target_0209561c(M2C_FIELD(&target_02254130, u8 **, 0x28), 0, 0x60);
    }
    target_02095540(arg0, M2C_FIELD(&target_02254130, s32 *, 0x4C), 0xC0);
    if (target_02225fb9() == 1) {
        M2C_FIELD(&target_02254130, s32 *, 0x2C) = 8;
        target_02094b80(temp_r4);
        return 1;
    }
    if ((M2C_FIELD(&target_02254130, s32 *, 0x2C) == 3) && (target_02085190(M2C_FIELD(&target_02254130, s32 *, 0x4C), M2C_FIELD(&target_02254130, u8 **, 0x28), M2C_FIELD(&target_02254130, s32 *, 0x58)) == 3)) {
        M2C_FIELD(&target_02254130, s32 *, 0x2C) = 8;
        target_02094b80(temp_r4);
        return 1;
    }
    target_02094b80(temp_r4);
    return 0;
}

s32 ov030_02226f60_usa_m2c(void) {
    target_02094c8c();
    return 1;
}

s32 ov030_02226184_usa_m2c(void) {
    s32 temp_r4;

    temp_r4 = target_02094b6c();
    if (M2C_FIELD(&target_02254130, s32 *, 0x2C) == 3) {
        if (target_02084e64() != 3) {
            target_02094b80(temp_r4);
            return 0;
        }
        M2C_FIELD(&target_02254130, s32 *, 0x2C) = 2;
        target_02094b80(temp_r4);
        return 1;
    }
    if (target_02225fb9() == 1) {
        M2C_FIELD(&target_02254130, s32 *, 0x2C) = 2;
        target_02094b80(temp_r4);
        return 1;
    }
    target_02094b80(temp_r4);
    return 0;
}

s32 ov030_0222631c_usa_m2c(void) {
    return M2C_FIELD(&target_02254130, s32 *, 0x2C);
}

s32 ov030_0222614c_usa_m2c(void) {
    s32 temp_r4;

    temp_r4 = target_02094b6c();
    if ((M2C_FIELD(&target_02254130, s32 *, 0x2C) == 7) && (target_02085394() == 3)) {
        M2C_FIELD(&target_02254130, s32 *, 0x2C) = 4;
        target_02094b80(temp_r4);
        return 1;
    }
    target_02094b80(temp_r4);
    return 0;
}

void ov030_02226410_usa_m2c(s32 arg0) {
    target_022263e1(arg0, 0);
}

void ov030_022263e0_usa_m2c(s32 arg0) {
    s32 temp_r4;

    temp_r4 = M2C_FIELD(&target_02254130, s32 *, 0x68) + 1;
    if ((temp_r4 != M2C_FIELD(&target_02254130, s32 *, 0x6C)) && (M2C_FIELD(&target_02254130, s32 *, 0x68) != (M2C_FIELD(&target_02254130, s32 *, 0x6C) + 3))) {
        (&target_022541b4)[M2C_FIELD(&target_02254130, s32 *, 0x68)] = arg0;
        M2C_FIELD(&target_02254130, s32 *, 0x68) = temp_r4;
        if (temp_r4 >= 4) {
            M2C_FIELD(&target_02254130, s32 *, 0x68) = 0;
        }
    }
}

