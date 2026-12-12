/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetIrqDisableBit target_02094b80
#define DisableIrq target_02094b6c
#define OS_Sleep target_020936b0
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


 target_0207a5f4();
 target_0207a810();
 OS_Sleep();
 target_0209397c();
 DisableIrq();
 SetIrqDisableBit();
extern M2C_UNK target_02253fa0;
extern M2C_UNK target_022540e0;
extern s32 target_02225909();
s32 target_02084af0();
s32 target_02084c60();
s32 target_02084e64();
s32 target_02085394();
void target_02225651();

void ov030_02224f50_usa_m2c(void) {
    target_0207a810();
}

void ov030_02225144_usa_m2c(s32 arg0) {
    target_0209397c(&target_02253fa0, arg0, 0);
}

void ov030_02225130_usa_m2c(s32 arg0) {
    target_0209397c(&target_02253fa0, arg0, 0);
}

s32 ov030_02224fd8_usa_m2c(s8 *arg0) {
    s32 var_r2;

    var_r2 = 0;
    if (*arg0 != 0) {
        do {
            var_r2 += 1;
        } while (*(arg0 + var_r2) != 0);
    }
    return var_r2;
}

void ov030_02224f3c_usa_m2c(void) {
    target_0207a5f4();
}

s32 ov030_02225bf4_usa_m2c(void (*arg0)(s32), s32 arg1, s32 arg2) {
    s32 sp0;
    s32 temp_r0;
    s32 temp_r4;
    s32 temp_r6;
    s32 temp_r6_2;

    sp0 = arg2;
    temp_r4 = DisableIrq();
    temp_r0 = (arg1 + 0x53) & ~3;
    M2C_FIELD(&target_022540e0, s32 *, 0x24) = arg1;
    M2C_FIELD(&target_022540e0, s32 *, 8) = temp_r0;
    temp_r6 = (temp_r0 + 0x2F) & ~0x1F;
    M2C_FIELD(&target_022540e0, s32 *, 0) = temp_r6;
    temp_r6_2 = (temp_r6 + 0x231F) & ~0x1F;
    M2C_FIELD(&target_022540e0, s32 *, 0x20) = temp_r6_2;
    M2C_FIELD(temp_r0, s32 *, 4) = (s32) ((temp_r6_2 + 0xDF) & ~0x1F);
    M2C_FIELD(M2C_FIELD(&target_022540e0, s32 *, 8), s32 *, 8) = (s32) ((arg1 + sp0) - M2C_FIELD(M2C_FIELD(&target_022540e0, s32 *, 8), s32 *, 4));
    M2C_FIELD(M2C_FIELD(&target_022540e0, s32 *, 8), s32 *, 0xC) = 0;
    M2C_FIELD(M2C_FIELD(&target_022540e0, s32 *, 8), s32 *, 0) = 3;
    M2C_FIELD(&target_022540e0, void (**)(s32), 0x1C) = arg0;
    if (M2C_FIELD(&target_022540e0, s32 *, 0x18) == 0) {
        if (target_02084af0(M2C_FIELD(&target_022540e0, s32 *, 0), 0x2300) != 0) {
            SetIrqDisableBit(temp_r4);
            return 0;
        }
        M2C_FIELD(&target_022540e0, s32 *, 0x18) = 1;
        goto block_4;
    }
block_4:
    if (M2C_FIELD(&target_022540e0, s32 *, 0x18) == 1) {
        if (target_02084c60(M2C_FIELD(&target_022540e0, s32 *, 8), target_02225651) != 3) {
            SetIrqDisableBit(temp_r4);
            return 0;
        }
        M2C_FIELD(&target_022540e0, s32 *, 0x18) = 4;
        SetIrqDisableBit(temp_r4);
        return 1;
    }
    SetIrqDisableBit(temp_r4);
    return 0;
}

void ov030_02225634_usa_m2c(void) {
    OS_Sleep();
}

s32 ov030_02225ae0_usa_m2c(void) {
    s32 temp_r4;

    temp_r4 = DisableIrq();
    if ((M2C_FIELD(&target_022540e0, s32 *, 0x18) == 7) && (target_02085394() == 3)) {
        M2C_FIELD(&target_022540e0, s32 *, 0x18) = 4;
        SetIrqDisableBit(temp_r4);
        return 1;
    }
    SetIrqDisableBit(temp_r4);
    return 0;
}

s32 ov030_02225b18_usa_m2c(void) {
    s32 temp_r4;

    temp_r4 = DisableIrq();
    if (M2C_FIELD(&target_022540e0, s32 *, 0x18) == 3) {
        if (target_02084e64() != 3) {
            SetIrqDisableBit(temp_r4);
            return 0;
        }
        M2C_FIELD(&target_022540e0, s32 *, 0x18) = 2;
        SetIrqDisableBit(temp_r4);
        return 1;
    }
    if (target_02225909() == 1) {
        M2C_FIELD(&target_022540e0, s32 *, 0x18) = 2;
        SetIrqDisableBit(temp_r4);
        return 1;
    }
    SetIrqDisableBit(temp_r4);
    return 0;
}

