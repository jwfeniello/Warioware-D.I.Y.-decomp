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
s32 target_02095790(void);
s32 target_020957a4(s32);
s32 target_0209c5d0();

s32 main_0209ceb0_eur_m2c_records_members_sweep_sp2p4_natural(u32 *arg0) {
    u16 sp0;
    s32 temp_r0;

    temp_r0 = target_0209c5d0(0xF, 6, &sp0);
    if (temp_r0 != 0) {
        return temp_r0;
    }
    if (arg0 != NULL) {
        *arg0 = (u32) sp0;
    }
    return temp_r0;
}

s32 main_0209cf4c_eur_m2c_records_members_sweep_sp2p4_natural(u32 *arg0, s32 arg1) {
    s32 temp_r0;
    u32 temp_r1;
    u32 var_r1;
    u32 var_r2;

    if (arg0 == NULL) {
        return (s32) arg0;
    }
    temp_r0 = target_02095790();
    var_r1 = *arg0;
    var_r2 = var_r1;
    if (var_r1 != 0) {
loop_3:
        if (var_r1 == arg1) {
            temp_r1 = M2C_FIELD(var_r1, u32 *, 8);
            if (var_r1 == var_r2) {
                *arg0 = temp_r1;
            } else {
                M2C_FIELD(var_r2, u32 *, 8) = temp_r1;
            }
        } else {
            var_r2 = var_r1;
            var_r1 = M2C_FIELD(var_r1, u32 *, 8);
            if (var_r1 != 0) {
                goto loop_3;
            }
        }
    }
    return target_020957a4(temp_r0);
}

