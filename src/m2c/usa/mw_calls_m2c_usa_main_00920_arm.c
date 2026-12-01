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


 target_0201eef0();
 target_0201ef1c();
 target_0201ef74();
 target_0201fbf0();
 target_0201fc40();
 target_0201fc80();
 target_0201fe10();
 target_0201febc();
 target_0201ff60();
 target_0201ffa0();
 target_0201fff4();
 target_02020048();
 target_020200cc();
 target_02020120();
 target_020202fc();
 target_02020350();
 target_020204f4();
 target_020205bc();
 target_02020610();
 target_02020664();
 target_020206b8();
extern void *target_021a2b34;

void main_0201ffa0_usa_m2c(void *arg0, void *arg1) {
    if (M2C_FIELD(arg1, u16 *, 2) != 0) {
        target_0201ef74(arg0, 1);
        target_0201ef1c(arg0, 0xB);
        return;
    }
    target_0201eef0(arg0, 0xB);
}

void main_0201fc24_usa_m2c(void *arg0) {
    target_0201fc40(target_021a2b34, arg0);
}

void main_02020648_usa_m2c(void *arg0) {
    target_02020664(target_021a2b34, arg0);
}

void main_020200cc_usa_m2c(void *arg0, void *arg1) {
    if (M2C_FIELD(arg1, u16 *, 2) != 0) {
        target_0201ef74(arg0, 1);
        target_0201ef1c(arg0, 0xB);
        return;
    }
    target_0201eef0(arg0, 0xB);
}

void main_020202fc_usa_m2c(void *arg0, void *arg1) {
    if (M2C_FIELD(arg1, u16 *, 2) != 0) {
        target_0201ef74(arg0, 5);
        target_0201ef1c(arg0, 0xB);
        return;
    }
    target_0201eef0(arg0, 0xB);
}

void main_0201fdf4_usa_m2c(void *arg0) {
    target_0201fe10(target_021a2b34, arg0);
}

void main_02020664_usa_m2c(void *arg0, void *arg1) {
    if (M2C_FIELD(arg1, u16 *, 2) != 0) {
        target_0201ef74(arg0, 5);
        target_0201ef1c(arg0, 0xB);
        return;
    }
    target_0201eef0(arg0, 0xB);
}

void main_0201ffd8_usa_m2c(void *arg0) {
    target_0201fff4(target_021a2b34, arg0);
}

void main_02020334_usa_m2c(void *arg0) {
    target_02020350(target_021a2b34, arg0);
}

void main_0201fea0_usa_m2c(void *arg0) {
    target_0201febc(target_021a2b34, arg0);
}

void main_0202069c_usa_m2c(M2C_UNK arg0) {
    target_020206b8(target_021a2b34, arg0);
}

void main_0201fff4_usa_m2c(void *arg0, void *arg1) {
    if (M2C_FIELD(arg1, u16 *, 2) != 0) {
        target_0201ef74(arg0, 1);
        target_0201ef1c(arg0, 0xB);
        return;
    }
    target_0201eef0(arg0, 0xB);
}

void main_0202002c_usa_m2c(void *arg0) {
    target_02020048(target_021a2b34, arg0);
}

void main_0201fc64_usa_m2c(void *arg0) {
    target_0201fc80(target_021a2b34, arg0);
}

void main_020200b0_usa_m2c(void *arg0) {
    target_020200cc(target_021a2b34, arg0);
}

void main_020205bc_usa_m2c(void *arg0, void *arg1) {
    if (M2C_FIELD(arg1, u16 *, 2) != 0) {
        target_0201ef74(arg0, 5);
        target_0201ef1c(arg0, 0xB);
        return;
    }
    target_0201eef0(arg0, 0xB);
}

void main_020205a0_usa_m2c(void *arg0) {
    target_020205bc(target_021a2b34, arg0);
}

void main_02020104_usa_m2c(void *arg0) {
    target_02020120(target_021a2b34, arg0);
}

void main_020205f4_usa_m2c(void *arg0) {
    target_02020610(target_021a2b34, arg0);
}

void main_0201fc40_usa_m2c(void *arg0, void *arg1) {
    u16 temp_r1;

    temp_r1 = M2C_FIELD(arg1, u16 *, 2);
    switch (temp_r1) {
    case 0:
        return;
    case 8:
        target_0201ef74(arg0, 1);
        return;
    }
}

void main_020202e0_usa_m2c(void *arg0) {
    target_020202fc(target_021a2b34, arg0);
}

void main_020204d8_usa_m2c(void *arg0) {
    target_020204f4(target_021a2b34, arg0);
}

void main_0201ff44_usa_m2c(void *arg0) {
    target_0201ff60(target_021a2b34, arg0);
}

void main_02020610_usa_m2c(void *arg0, void *arg1) {
    if (M2C_FIELD(arg1, u16 *, 2) != 0) {
        target_0201ef74(arg0, 5);
        target_0201ef1c(arg0, 0xB);
        return;
    }
    target_0201eef0(arg0, 0xB);
}

void main_0201ff84_usa_m2c(void *arg0) {
    target_0201ffa0(target_021a2b34, arg0);
}

void main_0201fbd4_usa_m2c(void *arg0) {
    target_0201fbf0(target_021a2b34, arg0);
}

