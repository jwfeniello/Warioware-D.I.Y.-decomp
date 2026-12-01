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
s32 target_02030964();
s32 target_0203099c();
s32 target_020ab570();

s32 main_0203187c_usa_m2c_flowtables_sweep_sp2p4_loop0_s(s32 arg0, M2C_UNK arg1, s32 arg2) {
    s32 var_r6;

    var_r6 = 0;
    while (var_r6 < 0xF) {
        if ((var_r6 != arg2) && (target_02030964(arg0, var_r6) != 0) && (target_020ab570((var_r6 * 0x88) + (arg0 + 0xB106), arg1) == 0)) {
            return 1;
        }
        var_r6 += 1;
    }
    return 0;
}

s32 main_020318e8_usa_m2c_flowtables_sweep_sp2p4_loop0_s(s32 arg0, M2C_UNK arg1, s32 arg2, s32 arg3) {
    s32 var_r7;

    var_r7 = 0;
    while (var_r7 < 4) {
        if ((var_r7 != arg3) && (target_0203099c(arg0, arg2, var_r7) != 0) && (target_020ab570((var_r7 * 0x1C) + ((arg2 * 0x88) + (arg0 + 0xB11F)), arg1) == 0)) {
            return 1;
        }
        var_r7 += 1;
    }
    return 0;
}

