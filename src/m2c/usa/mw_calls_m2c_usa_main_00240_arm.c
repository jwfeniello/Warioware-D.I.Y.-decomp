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


 target_02002b00();
 target_020084d0();
 target_020085d4();
 target_020954c8();
 target_020b5f70();
M2C_UNK ** target_0200794c();
extern M2C_UNK target_020c88a4;
s32 target_02008ac0();
void target_02007930();

s32 main_02007da8_usa_m2c(s32 arg0) {
    target_020b5f70(arg0, 7, 0xC, target_02007930, target_0200794c);
    return arg0;
}

void main_020079ec_usa_m2c(void *arg0, s32 arg1) {
    target_020954c8(arg1, M2C_FIELD(arg0, s32 *, 4), M2C_FIELD(arg0, u16 *, 8));
}

s32 main_02007eb0_usa_m2c(s32 arg0) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r1;
    s32 var_r2;

    temp_r1 = arg0 & 0x30;
    var_r2 = 0;
    switch (temp_r1) {
    case 16:
        temp_r0 = arg0 & 0xC;
        switch (temp_r0) {
        case 4:
            break;
        case 8:
            var_r2 = 1;
            break;
        }
        break;
    case 32:
        temp_r0_2 = arg0 & 0xC;
        switch (temp_r0_2) {
        case 8:
            var_r2 = 3;
            break;
        case 4:
            var_r2 = 2;
            break;
        }
        break;
    }
    return var_r2;
}

void main_020085c0_usa_m2c(s32 arg0, s32 arg1) {
    target_020084d0(arg0, arg1 << 5, 0x20);
}

void main_020086d8_usa_m2c(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg3 == 0) {
        return;
    }
    if (arg0 & 0x10) {
        if (arg0 & 4) {
            target_02002b00(&target_020c88a4, arg1, arg2 + target_02008ac0(arg0 & ~0x28), arg3, 1);
        }
        if (arg0 & 8) {
            target_02002b00(&target_020c88a4, arg1, arg2 + target_02008ac0(arg0 & ~0x24), arg3, 1);
        }
    }
    if (!(arg0 & 0x20)) {
        return;
    }
    if (arg0 & 4) {
        target_02002b00(&target_020c88a4, arg1, arg2 + target_02008ac0(arg0 & ~0x18), arg3, 1);
    }
    if (!(arg0 & 8)) {
        return;
    }
    target_02002b00(&target_020c88a4, arg1, arg2 + target_02008ac0(arg0 & ~0x14), arg3, 1);
}

void main_020086c4_usa_m2c(s32 arg0, s32 arg1) {
    target_020085d4(arg0, arg1 << 5, 0x20);
}

