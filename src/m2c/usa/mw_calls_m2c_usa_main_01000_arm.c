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


 target_02020b8c();
 target_02022e68();
 target_02022ec4();
 target_02023130();
 target_02024eac();
 target_02024fd8();
 target_020956d8();
s32 target_020249b4();
s32 target_02024bf8();
s32 target_02024d68();
s32 target_02024db4();
s32 target_02025094();
s8 target_02022f04();
u8 target_02022e04();

u8 main_020223b4_usa_m2c(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x317C) != 0) {
        return 1U;
    }
    if (M2C_FIELD(arg0, u8 *, 0x317E) != 0) {
        return 1U;
    }
    if (M2C_FIELD(arg0, s32 *, 0x3180) != 0) {
        return 1U;
    }
    return M2C_FIELD(arg0, u8 *, 0x31F6);
}

void main_02021dd0_usa_m2c(void *arg0, s32 arg1) {
    s32 temp_r0;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x31C0);
    if ((temp_r0 != 0) && (arg1 != 0)) {
        target_020956d8(temp_r0, arg1, 0x40);
    }
}

s32 main_020221b8_usa_m2c(s32 *arg0, M2C_UNK arg1, M2C_UNK arg2, M2C_UNK arg3) {
    s32 temp_r4;

    if (M2C_FIELD(arg0, u8 *, 1) == 0) {
        target_02020b8c(0x8A7);
    }
    temp_r4 = target_02024d68(arg0, arg1, arg2, arg3);
    target_02024fd8(arg0);
    return temp_r4;
}

void main_02022258_usa_m2c(s32 *arg0, s32 arg1) {
    if (M2C_FIELD(arg0, u8 *, 1) == 0) {
        target_02020b8c(0x8C5);
    }
    target_02024eac(arg0, arg1);
    target_02024fd8(arg0);
}

void main_02022d3c_usa_m2c(s32 *arg0) {
    s32 temp_r0;

    if (M2C_FIELD(arg0, u8 *, 1) != 0) {
        target_02020b8c(0xC1C);
    }
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x14);
    switch (temp_r0) {
    case 0:
        target_02022e68(arg0);
        return;
    case 1:
        if (M2C_FIELD(arg0, u8 *, 0) == 0) {
            target_02020b8c(0xC89);
        }
        target_02023130(arg0, 2);
        return;
    default:
        target_02020b8c(0xC24);
        return;
    }
}

s32 main_0202220c_usa_m2c(s32 *arg0, s32 *arg1, s32 arg2) {
    s32 temp_r4;

    if (M2C_FIELD(arg0, u8 *, 1) == 0) {
        target_02020b8c(0x8AF);
    }
    temp_r4 = target_02024db4(arg0, arg1, arg2);
    target_02024fd8(arg0);
    return temp_r4;
}

s32 main_02022154_usa_m2c(s32 *arg0, s32 *arg1, s32 arg2, s32 arg3, u8 arg4) {
    s32 temp_r4;

    if (M2C_FIELD(arg0, u8 *, 1) == 0) {
        target_02020b8c(0x87F);
    }
    temp_r4 = target_02024bf8(arg0, arg1, arg2, arg3, (s32) arg4);
    target_02024fd8(arg0);
    return temp_r4;
}

s32 main_02021df4_usa_m2c(void *arg0, s32 arg1) {
    s32 temp_r0;

    if (M2C_FIELD(arg0, u8 *, 0xA4) != 0) {
        temp_r0 = M2C_FIELD(arg0, s32 *, 0x98);
        if ((temp_r0 != 0) && (arg1 != 0)) {
            target_020956d8(temp_r0, arg1, 0xC);
            return 1;
        }
    }
    return 0;
}

void main_02022db8_usa_m2c(s32 *arg0, u8 arg1) {
    if (M2C_FIELD(arg0, u8 *, 1) != 0) {
        target_02020b8c(0xC2C);
    }
    if (target_02022e04(arg0) == 0) {
        return;
    }
    M2C_FIELD(arg0, s8 *, 0xF6C) = 1;
    M2C_FIELD(arg0, u8 *, 0xF6D) = arg1;
    target_02022ec4(arg0);
}

s32 main_02022cec_usa_m2c(s32 *arg0) {
    s32 var_r4;

    if (target_02022f04() == 0) {
        M2C_FIELD(arg0, s8 *, 0xF64) = 1;
        target_02022ec4(arg0);
    }
    var_r4 = 1;
    if (target_02022f04(arg0) == 0) {
        var_r4 = 0;
    }
    if (target_02025094(arg0) == 0) {
        var_r4 = 0;
    }
    return var_r4;
}

s32 main_02021e24_usa_m2c(void) {
    if (target_020249b4() & 1) {
        return 1;
    }
    return 0;
}

u8 main_020222e8_usa_m2c(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x3149) != 0) {
        return 1U;
    }
    if (M2C_FIELD(arg0, u8 *, 0x314B) != 0) {
        return 1U;
    }
    if (M2C_FIELD(arg0, u8 *, 0x314C) != 0) {
        return 1U;
    }
    if (M2C_FIELD(arg0, u8 *, 0x314D) != 0) {
        return 1U;
    }
    if (M2C_FIELD(arg0, u8 *, 0x315C) != 0) {
        return 1U;
    }
    if (M2C_FIELD(arg0, u8 *, 0x315D) != 0) {
        return 1U;
    }
    if (M2C_FIELD(arg0, u8 *, 0x316C) != 0) {
        return 1U;
    }
    return M2C_FIELD(arg0, u8 *, 0x31E6);
}

