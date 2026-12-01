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


 target_0205122c();
 target_02053858();
 target_02055f18();
 target_020767e4();
 target_02076df8();
 target_02076ed8();
 target_02092cfc();
extern M2C_UNK target_020c70d8;
extern M2C_UNK target_020c70ec;
extern M2C_UNK target_020c7120;
extern M2C_UNK target_020c7128;
extern M2C_UNK target_020c713c;
extern M2C_UNK target_020c714c;
extern M2C_UNK target_020c7160;
extern M2C_UNK target_020c7174;
extern M2C_UNK target_020c7188;
extern M2C_UNK target_020c7198;
extern M2C_UNK target_020c71a8;
extern M2C_UNK target_020c71b8;
extern M2C_UNK target_020c71cc;
extern M2C_UNK target_020c71dc;
extern M2C_UNK target_020c71f0;
extern M2C_UNK target_020c7200;
extern M2C_UNK target_020c720c;
extern M2C_UNK target_020c7218;
extern M2C_UNK target_020c7228;
extern M2C_UNK target_020c7234;
extern M2C_UNK target_020c726c;
extern M2C_UNK target_020c738c;
extern M2C_UNK target_020c7470;
extern M2C_UNK target_020c7524;
extern M2C_UNK target_020c752c;
extern s32 target_020767d8();
extern s8 target_021cd8c4;
s32 target_02056984();
s32 target_020ab570();
void target_02076b54();

s32 main_0207682c_usa_m2c(M2C_UNK arg0, s32 *arg1) {
    s32 sp0;

    if (target_020767e4(arg0, &target_020c70d8, &sp0) == 0) {
        return 0;
    }
    *arg1 = target_020767d8(sp0);
    return 1;
}

void main_02076534_usa_m2c(void) {
    target_0205122c();
}

s32 main_02076928_usa_m2c(s32 arg0) {
    switch (arg0) {
    case 0:
        return 0;
    case 1:
        return 6;
    default:
        return 4;
    }
}

void main_0207691c_usa_m2c(void) {
    target_0205122c();
}

s32 main_02076954_usa_m2c(M2C_UNK *arg0) {
    if (target_020ab570(arg0, &target_020c7120) == 0) {
        return 0;
    }
    if (target_020ab570(arg0, &target_020c7128) == 0) {
        return 1;
    }
    if (target_020ab570(arg0, &target_020c713c) == 0) {
        return 2;
    }
    if (target_020ab570(arg0, &target_020c714c) == 0) {
        return 7;
    }
    if (target_020ab570(arg0, &target_020c7160) == 0) {
        return 8;
    }
    if (target_020ab570(arg0, &target_020c7174) == 0) {
        return 9;
    }
    if (target_020ab570(arg0, &target_020c7188) == 0) {
        return 0xA;
    }
    if (target_020ab570(arg0, &target_020c7198) == 0) {
        return 0xB;
    }
    if (target_020ab570(arg0, &target_020c71a8) == 0) {
        return 0xC;
    }
    if (target_020ab570(arg0, &target_020c71b8) == 0) {
        return 0xD;
    }
    if (target_020ab570(arg0, &target_020c71cc) == 0) {
        return 0xE;
    }
    if (target_020ab570(arg0, &target_020c71dc) == 0) {
        return 0xF;
    }
    if (target_020ab570(arg0, &target_020c71f0) == 0) {
        return 0x10;
    }
    if (target_020ab570(arg0, &target_020c7200) == 0) {
        return 0x11;
    }
    if (target_020ab570(arg0, &target_020c720c) == 0) {
        return 0x12;
    }
    if (target_020ab570(arg0, &target_020c7218) == 0) {
        return 0x13;
    }
    if (target_020ab570(arg0, &target_020c7228) == 0) {
        return 0x14;
    }
    if (target_020ab570(arg0, &target_020c7234) == 0) {
        return 0x15;
    }
    return 0x16;
}

void main_02076870_usa_m2c(M2C_UNK arg0, s32 *arg1) {
    target_020767e4(arg0, &target_020c70ec, arg1);
}

void main_02076d98_usa_m2c(void *arg0) {
    if (target_021cd8c4 == 0) {
        target_02092cfc(&target_021cd8c4, 0x80, &target_020c726c, M2C_FIELD(arg0, s32 *, 0) + 4);
    }
    target_02053858(&target_021cd8c4, M2C_FIELD(M2C_FIELD(arg0, void **, 0x20), s32 *, 8), M2C_FIELD(arg0, s32 *, 0x18), target_02076b54, arg0);
}

s32 main_02077284_usa_m2c(void *arg0) {
    void *temp_r4;

    temp_r4 = M2C_FIELD(arg0, void **, 8);
    target_02055f18(M2C_FIELD(arg0, s32 *, 0x18), &target_020c7470, &target_020c7524, M2C_FIELD(temp_r4, void **, 0));
    target_02076ed8(arg0, M2C_FIELD(temp_r4, s32 *, 4), M2C_FIELD(temp_r4, s32 *, 8));
    return 0;
}

s32 main_020772c0_usa_m2c(void *arg0) {
    if (target_02056984(M2C_FIELD(arg0, s32 *, 0x1C), &target_020c752c, M2C_FIELD(arg0, s32 *, 0xC)) == 0) {
        return 5;
    }
    return 0;
}

void main_020772ec_usa_m2c(void *arg0) {
    target_02076df8(arg0, &target_020c738c);
}

