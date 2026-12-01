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


 target_01ff8178();
 target_0200f084();
 target_0202a4ec();
 target_0202c25c();
 target_0202fee4();
 target_02030260();
 target_0203566c();
 target_021e078c();
 target_021e31d0();
 target_021f1b0c();
 target_021f33e4();
 target_021f697c();
 target_021f6a54();
 target_021f7188();
 target_021f7d38();
 target_021f84ec();
 target_021fab54();
 target_021fae68();
 target_021fccf0();
 target_021fd060();
 target_0220672c();
extern M2C_UNK target_021a2d24;
extern M2C_UNK target_021b5d24;
extern M2C_UNK target_021cad24;
extern s32 target_021a2c24;
extern s32 target_021c5d24;
extern u8 target_021a2b70;
s32 target_0202a4fc();

void ov019_021e583c_usa_m2c(void *arg0) {
    s32 temp_r2;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 temp_r6;
    s32 temp_r6_2;

    temp_r2 = M2C_FIELD(arg0, s32 *, 0x2B730);
    switch (temp_r2) {
    case 0x1:
        target_021f6a54();
        target_021f7d38(arg0);
        target_021fab54(arg0);
        break;
    case 0xD:
        temp_r5 = M2C_FIELD(arg0, s32 *, 0x2B858);
        temp_r6 = M2C_FIELD(arg0, s32 *, 0x2B85C);
        target_021f1b0c(arg0, 0, 0x11, 1);
        M2C_FIELD(arg0, s32 *, 0x2B858) = temp_r5;
        M2C_FIELD(arg0, s32 *, 0x2B85C) = temp_r6;
        target_021f697c(arg0, 0x17, 1, M2C_FIELD(arg0, s32 *, 0x2B858) + M2C_FIELD(arg0, s32 *, 0x2B864), M2C_FIELD(arg0, s32 *, 0x2B868));
        target_021fae68(arg0);
        break;
    case 0x40:
        target_021f7188();
        target_021f84ec(arg0);
        target_021fccf0(arg0);
        break;
    case 0x41:
        temp_r5_2 = M2C_FIELD(arg0, s32 *, 0x2B858);
        temp_r6_2 = M2C_FIELD(arg0, s32 *, 0x2B85C);
        target_021f33e4(arg0, 0, 0x11, 1);
        M2C_FIELD(arg0, s32 *, 0x2B858) = temp_r5_2;
        M2C_FIELD(arg0, s32 *, 0x2B85C) = temp_r6_2;
        target_021f697c(arg0, 0x17, 1, M2C_FIELD(arg0, s32 *, 0x2B858) + M2C_FIELD(arg0, s32 *, 0x2B864), M2C_FIELD(arg0, s32 *, 0x2B868));
        target_021fd060(arg0);
        break;
    }
    M2C_FIELD(arg0, u8 *, 0x58) = (u8) (M2C_FIELD(arg0, u8 *, 0x58) & ~0x80);
}

void ov019_021e330c_usa_m2c(void *arg0) {
    target_021e31d0(arg0, 0);
}

void ov019_021e0738_usa_m2c(s32 arg0) {
    target_0200f084(arg0 + 0x6E98, 0, 0, 8, 4);
}

void ov019_021e0710_usa_m2c(s32 arg0) {
    target_0200f084(arg0 + 0x6E98, 0, -0x20, 8, 4);
}

void ov019_021e031c_usa_m2c(void *arg0) {
    s32 temp_r4;

    target_0203566c();
    if (target_021a2c24 == 4) {
        target_021a2b70 = 1;
        target_0220672c(arg0);
        temp_r4 = M2C_FIELD(&target_021cad24, s32 *, 0xB54);
        if (target_0202a4fc(&target_021a2d24, 0, temp_r4) == 1) {
            target_0202a4ec(&target_021a2d24, 0, temp_r4, 2);
            target_0202c25c(&target_021a2d24);
        }
    }
    target_021e078c(arg0);
}

void ov019_021e5f58_usa_m2c(void *arg0) {
    s32 temp_r2;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 temp_r6;
    s32 temp_r6_2;

    temp_r2 = M2C_FIELD(arg0, s32 *, 0x2B730);
    switch (temp_r2) {
    case 0x1:
        target_021f6a54();
        target_021f7d38(arg0);
        target_021fab54(arg0);
        break;
    case 0xD:
        temp_r5 = M2C_FIELD(arg0, s32 *, 0x2B858);
        temp_r6 = M2C_FIELD(arg0, s32 *, 0x2B85C);
        target_021f1b0c(arg0, 0, 0x11, 1);
        M2C_FIELD(arg0, s32 *, 0x2B858) = temp_r5;
        M2C_FIELD(arg0, s32 *, 0x2B85C) = temp_r6;
        target_021f697c(arg0, 0x17, 1, M2C_FIELD(arg0, s32 *, 0x2B858) + M2C_FIELD(arg0, s32 *, 0x2B864), M2C_FIELD(arg0, s32 *, 0x2B868));
        target_021fae68(arg0);
        break;
    case 0x40:
        target_021f7188();
        target_021f84ec(arg0);
        target_021fccf0(arg0);
        break;
    case 0x41:
        temp_r5_2 = M2C_FIELD(arg0, s32 *, 0x2B858);
        temp_r6_2 = M2C_FIELD(arg0, s32 *, 0x2B85C);
        target_021f33e4(arg0, 0, 0x11, 1);
        M2C_FIELD(arg0, s32 *, 0x2B858) = temp_r5_2;
        M2C_FIELD(arg0, s32 *, 0x2B85C) = temp_r6_2;
        target_021f697c(arg0, 0x17, 1, M2C_FIELD(arg0, s32 *, 0x2B858) + M2C_FIELD(arg0, s32 *, 0x2B864), M2C_FIELD(arg0, s32 *, 0x2B868));
        target_021fd060(arg0);
        break;
    }
    M2C_FIELD(arg0, u8 *, 0x58) = (u8) (M2C_FIELD(arg0, u8 *, 0x58) & ~0x80);
}

void ov019_021e029c_usa_m2c(void) {
    target_0202fee4(&target_021b5d24, target_021c5d24);
}

void ov019_021e023c_usa_m2c(s32 arg0) {
    target_01ff8178(arg0 + 0x53138);
}

void ov019_021e0250_usa_m2c(void) {
    target_02030260(&target_021b5d24, target_021c5d24);
}

