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
extern M2C_UNK target_021cad24;
s32 target_0202de9c(s32);
s32 target_022063dc(void *);
s32 target_02206698(void *);
void target_0200ee2c(void *, s32);
void target_02011960(void *, s32, s32);

void ov019_021fd060_usa_m2c_consensus_integers_sweep_sp2p4_boolean(void *arg0) {
    s32 temp_r4;
    s32 temp_r5;
    s32 var_r1;
    s32 var_r1_2;
    s32 var_r1_3;
    s32 var_r1_4;
    s32 var_r1_5;

    temp_r4 = M2C_FIELD(arg0, s32 *, 0x2B76C) * 6;
    temp_r5 = M2C_FIELD(&target_021cad24, s32 *, 0xB2C) + 0xE5B9;
    var_r1 = target_02206698(arg0) == 0;
    target_0200ee2c(arg0 + 0x3368, var_r1);
    target_0200ee2c(arg0 + 0x34D8, target_02206698(arg0));
    target_0200ee2c(arg0 + 0x3648, 0);
    var_r1_2 = target_02206698(arg0) == 0;
    target_0200ee2c(arg0 + 0x4618, var_r1_2);
    target_0200ee2c(arg0 + 0x37B8, 0);
    target_02011960(arg0 + 0x4618, 0, 0);
    var_r1_3 = (target_022063dc(arg0) == 0) && ((s32) M2C_FIELD(arg0, s32 *, 0x2B808) >= 1) && ((s32) M2C_FIELD(arg0, s32 *, 0x2B808) <= (s32) (target_0202de9c(temp_r5 + temp_r4) - 1));
    target_0200ee2c(arg0 + 0x4788, var_r1_3);
    var_r1_4 = (target_022063dc(arg0) == 0) && ((s32) M2C_FIELD(arg0, s32 *, 0x2B808) <= (s32) (target_0202de9c(temp_r5 + temp_r4) - 2));
    target_0200ee2c(arg0 + 0x48F8, var_r1_4);
    target_0200ee2c(arg0 + 0x4A68, 0);
    if (M2C_FIELD(arg0, s32 *, 0x2B808) == target_0202de9c(temp_r5 + temp_r4)) {
        target_0200ee2c(arg0 + 0x3368, 0);
        target_0200ee2c(arg0 + 0x3648, 1);
        target_0200ee2c(arg0 + 0x4618, 0);
    } else if (target_0202de9c(temp_r5 + temp_r4) == 1) {
        var_r1_5 = target_02206698(arg0) == 0;
        target_0200ee2c(arg0 + 0x3368, var_r1_5);
        target_0200ee2c(arg0 + 0x34D8, target_02206698(arg0));
        target_0200ee2c(arg0 + 0x4618, 0);
    }
    target_02011960(arg0 + 0x16650, 0, 0);
}

