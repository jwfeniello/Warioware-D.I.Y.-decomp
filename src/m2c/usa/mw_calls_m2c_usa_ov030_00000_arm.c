/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetIrqDisableBit target_02094b80
#define DisableIrq target_02094b6c
#define ConnectStart target_0220d2a0
#define ConnectAP target_0220d398
/* NAMES END */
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


 SetIrqDisableBit();
 target_0220c830();
 target_0220c9b8();
 target_0220ca10();
 target_0220cb7c();
extern M2C_UNK target_02252720;
s32 DisableIrq();
s32 target_0220cbb4();
u32 target_0220ca70();
u32 target_0220d25c();
u32 ConnectStart();
u32 ConnectAP();
u32 target_0220d8f4();
u32 target_0220dee8();
u32 target_0220dfc4();
u32 target_0220e794();
u32 target_0220e81c();

s32 ov030_0220c4a8_usa_m2c(void) {
    s32 temp_r4;
    s32 temp_r4_2;
    u32 var_r5;

    var_r5 = target_0220ca70();
    if (var_r5 == 1) {
        var_r5 = target_0220e794();
    } else if (var_r5 < 7U) {
        temp_r4_2 = DisableIrq();
        var_r5 = target_0220dfc4();
        target_0220ca10();
        SetIrqDisableBit(temp_r4_2);
    } else if (var_r5 < 9U) {
        var_r5 = target_0220d25c();
    } else if (var_r5 < 0xAU) {
        var_r5 = target_0220dee8();
    } else if (var_r5 < 0x10U) {
        var_r5 = target_0220e81c();
    } else if (var_r5 == 0x11) {
        var_r5 = target_0220d8f4();
    }
    target_0220ca10(var_r5);
    if (var_r5 == 0x10) {
        temp_r4 = target_0220cbb4();
        target_0220cb7c();
        return temp_r4;
    }
    if (var_r5 != 0x12) {
        return 0;
    }
    target_0220cb7c();
    return -1;
}

u32 ov030_0220d25c_usa_m2c(void) {
    u32 var_r4;

    var_r4 = target_0220ca70();
    target_0220c9b8(0x10);
    switch (var_r4) {
    case 7:
        var_r4 = ConnectStart();
        break;
    case 8:
        var_r4 = ConnectAP();
        break;
    }
    return var_r4;
}

u8 ov030_0220c5e4_usa_m2c(void) {
    u32 temp_r0;
    u8 var_r4;

    var_r4 = 0xFF;
    temp_r0 = target_0220ca70();
    if ((temp_r0 >= 0xAU) && (temp_r0 <= 0x10U)) {
        var_r4 = M2C_FIELD(M2C_FIELD(&target_02252720, void **, 0xC), u8 *, 0x17);
    }
    return var_r4;
}

s32 ov030_0220cab0_usa_m2c(void) {
    return M2C_FIELD(M2C_FIELD(&target_02252720, void **, 0xC), s32 *, 0xC);
}

s32 ov030_0220d670_usa_m2c(void *arg0) {
    if (((u32) (M2C_FIELD(arg0, u8 *, 0xD0B) << 0x1E) >> 0x1E) == 1) {
        return 0x30000;
    }
    return 0x20000;
}

void ov030_0220cb7c_usa_m2c(void) {
    target_0220c830(8, M2C_FIELD(&target_02252720, s32 *, 8), 0xC);
    target_0220c830(0x10, M2C_FIELD(&target_02252720, s32 *, 0x10), 0xD18);
}

