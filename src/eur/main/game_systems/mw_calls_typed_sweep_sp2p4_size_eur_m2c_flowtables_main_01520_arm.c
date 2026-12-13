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
s32 target_020314bc();
s32 target_020ac194();

/* Older version, not used by the build: the current source of this function is src/object_expressions/usa/mw_calls_typed_size_main_020318e8_usa_flowtables_arm.c. */
s32 main_02032408_eur_m2c_flowtables_sweep_sp2p4_loop0_s(s32 arg0, M2C_UNK arg1, s32 arg2, s32 arg3) {
    s32 var_r7;

    var_r7 = 0;
    while (var_r7 < 4) {
        if ((var_r7 != arg3) && (target_020314bc(arg0, arg2, var_r7) != 0) && (target_020ac194((var_r7 * 0x1C) + ((arg2 * 0x88) + (arg0 + 0xB11F)), arg1) == 0)) {
            return 1;
        }
        var_r7 += 1;
    }
    return 0;
}

s32 main_02032b74_eur_m2c_flowtables_sweep_sp2p4_loop0_s(u8 *arg0, u8 *arg1) {
    s32 var_ip;
    u8 *var_r0;
    u8 *var_r1;
    u8 temp_r2;
    u8 temp_r3;

    var_r0 = arg0;
    var_r1 = arg1;
    if (var_r1 == NULL) {
        return 0;
    }
    var_ip = 0;
    while (var_ip < 0x2000) {
        temp_r3 = *var_r1;
        var_r1 += 1;
        temp_r2 = *var_r0;
        var_r0 += 1;
        if (temp_r3 != temp_r2) {
            return 0;
        }
        var_ip += 1;
    }
    return 1;
}

s32 main_02032d08_eur_m2c_flowtables_sweep_sp2p4_loop0_s(u8 *arg0, u8 *arg1) {
    s32 var_ip;
    u8 *var_r0;
    u8 *var_r1;
    u8 temp_r2;
    u8 temp_r3;

    var_r0 = arg0;
    var_r1 = arg1;
    if (var_r1 == NULL) {
        return 0;
    }
    var_ip = 0;
    while (var_ip < 0x3800) {
        temp_r3 = *var_r1;
        var_r1 += 1;
        temp_r2 = *var_r0;
        var_r0 += 1;
        if (temp_r3 != temp_r2) {
            return 0;
        }
        var_ip += 1;
    }
    return 1;
}

