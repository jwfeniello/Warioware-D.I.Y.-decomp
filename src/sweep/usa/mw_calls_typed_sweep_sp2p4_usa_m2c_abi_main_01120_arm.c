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
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
M2C_UNK * target_02002840();
M2C_UNK target_02002878();
M2C_UNK target_02020b8c();
M2C_UNK target_0202178c();
M2C_UNK target_020956d8();
extern M2C_UNK *target_021a2b38;
extern s32 target_020262ec();

void main_02026090_usa_m2c_abi_sweep_sp2p4_natural(s32 arg0, void **arg1, void *arg2) {
    if (arg2 == NULL) {
        target_02020b8c(0x1E4E);
    }
    if (arg0 != 1) {
        return;
    }
    M2C_FIELD(arg2, s32 *, 0x1030) = (s32) M2C_FIELD(*arg1, s32 *, 8);
    M2C_FIELD(arg2, s8 *, 0x1034) = 1;
}

void main_020260d4_usa_m2c_abi_sweep_sp2p4_natural(s32 arg0, s32 arg1, void *arg2) {
    if (arg2 == NULL) {
        target_02020b8c(0x1E64);
    }
    if (arg0 == 0) {
        return;
    }
    if (M2C_FIELD(arg2, s32 *, 0x103C) != arg1) {
        target_02020b8c(0x1E69);
    }
    target_020956d8(arg0, M2C_FIELD(arg2, s32 *, 0x1038), arg1);
}

s32 main_020261ac_usa_m2c_abi_sweep_sp2p4_natural(M2C_UNK *arg0, M2C_UNK arg1) {
    s32 (*temp_r1)(M2C_UNK);
    s32 var_r4;

    var_r4 = 0;
    if (M2C_FIELD(arg0, s32 (**)(M2C_UNK), 8) == NULL) {
        target_02020b8c(0x2097);
    }
    temp_r1 = M2C_FIELD(arg0, s32 (**)(M2C_UNK), 8);
    if (temp_r1 != NULL) {
        var_r4 = temp_r1(arg1);
    }
    if (var_r4 == 0) {
        target_02020b8c(0x209B);
    }
    if (var_r4 & 0x1F) {
        target_02020b8c(0x209C);
    }
    return var_r4;
}

void main_0202621c_usa_m2c_abi_sweep_sp2p4_natural(M2C_UNK *arg0, s32 arg1) {
    M2C_UNK (*temp_r1)(s32);

    if (M2C_FIELD(arg0, M2C_UNK (**)(s32), 0xC) == NULL) {
        target_02020b8c(0x20A7);
    }
    if (arg1 == 0) {
        target_02020b8c(0x20A8);
    }
    temp_r1 = M2C_FIELD(arg0, M2C_UNK (**)(s32), 0xC);
    if ((temp_r1 != NULL) && (arg1 != 0)) {
        temp_r1(arg1);
    }
}

M2C_UNK * main_02026318_usa_m2c_abi_sweep_sp2p4_natural(void) {
    M2C_UNK *var_r0;

    if (target_021a2b38 == NULL) {
        var_r0 = target_02002840(4);
        if (var_r0 != NULL) {
            var_r0 = target_020262ec();
        }
        target_021a2b38 = var_r0;
    }
    return target_021a2b38;
}

void main_02026358_usa_m2c_abi_sweep_sp2p4_natural(void) {
    M2C_UNK *temp_r4;
    M2C_UNK *temp_r5;

    temp_r5 = target_021a2b38;
    if (temp_r5 == NULL) {
        return;
    }
    if (temp_r5 != NULL) {
        temp_r4 = *temp_r5;
        if (temp_r4 != NULL) {
            target_0202178c(temp_r4);
            target_02002878(temp_r4);
        }
        target_02002878(temp_r5);
    }
    target_021a2b38 = NULL;
}

