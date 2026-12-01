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
extern u8 *target_021a2b90;
s32 target_020263b8();
s32 target_02026428();
s8 target_02026624();
s8 target_02026634();
s8 target_02026644();
void target_02200088();

void ov005_021ffffc_usa_m2c_sweep_sp2p4_natural_o2p(M2C_UNK arg0) {
    s32 temp_r4;
    s8 temp_r0;
    u32 var_r5;
    u8 *temp_r1;

    temp_r4 = target_020263b8();
    var_r5 = 0;
    do {
        M2C_FIELD(&target_021a2b90[var_r5], s8 *, 0x69A) = target_02026624(temp_r4, var_r5);
        M2C_FIELD(&target_021a2b90[var_r5], s8 *, 0x6CC) = target_02026634(temp_r4, var_r5);
        temp_r0 = target_02026644(temp_r4, var_r5);
        temp_r1 = &target_021a2b90[var_r5];
        var_r5 += 1;
        M2C_FIELD(temp_r1, s8 *, 0x6FE) = temp_r0;
    } while (var_r5 < 0x32U);
    if (target_02026428(temp_r4) == 0) {
        return;
    }
    target_02200088(arg0);
}

