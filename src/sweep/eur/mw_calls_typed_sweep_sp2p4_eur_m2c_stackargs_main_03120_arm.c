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
extern s8 target_021ce844;
s32 * target_0207d804(void *, void *);
s32 target_02094100(void *);
s32 target_020942d4(s32);
u8 * target_0207c5f4(u16);
void target_0207c6c4(u16);
void target_0207d97c(s32 *, s32);
void target_0207d990(s32 *, s32);
void target_0207d9a4(void *, void *, u32, s32);
void target_0207dae0(void *, void *, s32 *);

u8 * main_0207c7c0_eur_m2c_stackargs_sweep_sp2p4_natural(u16 arg0) {
    u32 var_r7;
    u32 var_r8;
    u8 *temp_r0;

    var_r7 = 0;
loop_1:
    target_0207c6c4(arg0);
    var_r8 = 0;
loop_2:
    if (M2C_FIELD(&target_021ce844, s32 *, 0x50) == 0) {
        return NULL;
    }
    target_020942d4(0x64);
    temp_r0 = target_0207c5f4(arg0);
    if (temp_r0 != NULL) {
        return temp_r0;
    }
    var_r8 += 1;
    if (var_r8 >= 0x14U) {
        var_r7 += 1;
        if (var_r7 >= 8U) {
            return NULL;
        }
        goto loop_1;
    }
    goto loop_2;
}

s32 main_0207dbcc_eur_m2c_stackargs_sweep_sp2p4_natural(void *arg0, void *arg1, u32 arg2) {
    s32 *temp_r0;
    u8 temp_r0_2;

    temp_r0 = target_0207d804(arg0, arg1);
    if (temp_r0 != NULL) {
        temp_r0_2 = M2C_FIELD(temp_r0, u8 *, 8);
        if (temp_r0_2 == 1) {
            target_0207dae0(arg0, arg1, temp_r0);
        } else if ((u32) (u8) (temp_r0_2 + 0xFD) <= 1U) {
            M2C_FIELD(temp_r0, s32 *, 0x28) = (s32) (M2C_FIELD(temp_r0, s32 *, 0x28) - 1);
            target_0207dae0(arg0, arg1, temp_r0);
        } else {
            target_0207d9a4(arg0, arg1, arg2, 0);
        }
        return 1;
    }
    return 0;
}

void main_0207e13c_eur_m2c_stackargs_sweep_sp2p4_natural(void *arg0, void *arg1, u32 arg2) {
    s32 *temp_r0;
    u8 temp_r1;

    temp_r0 = target_0207d804(arg0, arg1);
    if (temp_r0 == NULL) {
        return;
    }
    temp_r1 = M2C_FIELD(temp_r0, u8 *, 8);
    switch (temp_r1) {
    case 7:
        M2C_FIELD(temp_r0, s32 *, 0x24) = (s32) (M2C_FIELD(temp_r0, s32 *, 0x24) + 1);
        target_0207d97c(temp_r0, 0);
        M2C_FIELD(temp_r0, u8 *, 8) = 9U;
        return;
    case 8:
        M2C_FIELD(temp_r0, s32 *, 0x24) = (s32) (M2C_FIELD(temp_r0, s32 *, 0x24) + 1);
        target_0207d97c(temp_r0, 0);
        M2C_FIELD(temp_r0, u8 *, 8) = 0U;
        if (M2C_FIELD(temp_r0, s32 *, 4) != 2) {
            return;
        }
        M2C_FIELD(temp_r0, s32 *, 4) = 0;
        target_02094100((void *) M2C_FIELD(temp_r0, s32 *, 0));
        return;
    case 4:
        M2C_FIELD(temp_r0, s32 *, 0x24) = (s32) (M2C_FIELD(temp_r0, s32 *, 0x24) + 1);
        target_0207d990(temp_r0, 0);
        M2C_FIELD(temp_r0, u8 *, 8) = 6U;
        return;
    default:
        target_0207d9a4(arg0, arg1, arg2, 0);
        return;
    }
}

