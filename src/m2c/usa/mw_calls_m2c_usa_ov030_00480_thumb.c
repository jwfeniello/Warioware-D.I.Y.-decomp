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


 target_02224cdd();
 target_02224ea5();
 target_02224fc1();
extern M2C_UNK target_022509c4;
extern u8 target_02253f08;
s32 target_0207ac30();
s32 target_02224e85();
s32 target_02224fd9();
s32 target_022252b5();

s32 ov030_02224168_usa_m2c(u8 *arg0, u8 *arg1) {
    s32 var_r4;
    u32 temp_r6;

    var_r4 = 0;
    target_02224cdd(arg1, 8U, &target_022509c4, target_02224fd9(&target_022509c4));
    if (target_02224e85(arg0, arg1, 6) != 0) {
        var_r4 = -1;
    } else {
        temp_r6 = target_02224fc1(M2C_FIELD(arg0, u16 *, 6));
        if ((temp_r6 + 1) != target_02224fc1(M2C_FIELD(arg1, u16 *, 6))) {
            var_r4 = -2;
        }
    }
    return var_r4;
}

s32 ov030_02224124_usa_m2c(u32 arg0, u8 *arg1) {
    s32 var_r3;
    s32 var_r4;
    s32 var_r5;
    u8 *var_r6;

    var_r4 = 0;
    var_r6 = &target_02253f08;
    var_r5 = 0;
    var_r3 = 0;
loop_1:
    if (*var_r6 != 0) {
        var_r5 = 1;
    } else {
        var_r3 += 1;
        var_r6 += 1;
        if (var_r3 < 6) {
            goto loop_1;
        }
    }
    if (var_r5 != 0) {
        if (target_02224e85(&target_02253f08, arg1, 6) != 0) {
            var_r4 = 1;
        }
    } else if (arg0 != 0x1000) {
        var_r4 = 2;
    }
    return var_r4;
}

s32 ov030_022245e0_usa_m2c(s32 arg0) {
    s32 var_r2;

    var_r2 = 0;
    if (arg0 & 0x10) {
        var_r2 = 1;
    }
    return var_r2;
}

s32 ov030_02224e60_usa_m2c(void) {
    s32 var_r0;

    if (target_0207ac30() < 0) {
        return -1;
    }
    if (target_022252b5() != 0) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    return 0 - var_r0;
}

void ov030_02224db0_usa_m2c(u8 *arg0, u32 arg1, u8 *arg2) {
    s32 temp_r7;

    temp_r7 = (s32) (arg1 + (arg1 >> 0x1F)) >> 1;
    target_02224ea5(arg2, arg0 + temp_r7, (u32) temp_r7);
    target_02224ea5(&arg2[temp_r7], arg0, (u32) temp_r7);
    target_02224ea5(arg0, arg2, arg1);
}

