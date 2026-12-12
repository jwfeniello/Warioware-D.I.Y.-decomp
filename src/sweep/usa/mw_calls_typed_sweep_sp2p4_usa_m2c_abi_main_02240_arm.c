/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gsimalloc target_020511fc
#define gsifree target_0205122c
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
M2C_UNK gsifree();
M2C_UNK target_020519dc();
extern s32 target_02053c58();
extern s32 target_02053c7c();
s16 * gsimalloc();
s32 target_02053980();
s32 target_02053a9c();
void * target_02051abc();
void target_020539a4();
void target_02053a40();
void target_02053a78();

s16 * main_02053858_usa_m2c_abi_sweep_sp2p4_natural(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s16 *temp_r0;
    void *temp_r0_2;

    temp_r0 = gsimalloc(0x34);
    if (temp_r0 == NULL) {
        return NULL;
    }
    M2C_FIELD(temp_r0, s32 *, 0) = arg3;
    M2C_FIELD(temp_r0, s32 *, 4) = 0;
    M2C_FIELD(temp_r0, s32 *, 8) = arg0;
    M2C_FIELD(temp_r0, s32 *, 0xC) = arg1;
    M2C_FIELD(temp_r0, s32 *, 0x10) = arg2;
    M2C_FIELD(temp_r0, s32 *, 0x1C) = 0;
    M2C_FIELD(temp_r0, s32 *, 0x14) = 0;
    M2C_FIELD(temp_r0, s32 *, 0x18) = 0;
    M2C_FIELD(temp_r0, s32 *, 0x20) = arg4;
    M2C_FIELD(temp_r0, s32 *, 0x2C) = 0;
    M2C_FIELD(temp_r0, s32 *, 0x30) = 0;
    temp_r0_2 = target_02051abc();
    if (temp_r0_2 == NULL) {
        gsifree(temp_r0);
        return NULL;
    }
    M2C_FIELD(temp_r0_2, void (**)(void *), 0x28) = target_02053a78;
    M2C_FIELD(temp_r0_2, void (**)(void *), 0x24) = target_020539a4;
    M2C_FIELD(temp_r0_2, s32 (**)(void *), 0x34) = target_02053980;
    M2C_FIELD(temp_r0_2, s32 (**)(s16 *), 0x30) = target_02053a9c;
    M2C_FIELD(temp_r0_2, void (**)(void *), 0x2C) = target_02053a40;
    M2C_FIELD(temp_r0_2, s16 **, 0x20) = temp_r0;
    M2C_FIELD(temp_r0, void **, 0x24) = temp_r0_2;
    target_020519dc(temp_r0_2, 0);
    return temp_r0;
}

s32 main_02053c7c_usa_m2c_abi_sweep_sp2p4_natural(s8 *arg0) {
    s32 var_r2;
    s8 *var_r0;
    u8 temp_r3;

    var_r0 = arg0;
    var_r2 = 0;
    if (var_r0 == NULL) {
        return 0;
    }
    if (*var_r0 != 0) {
        do {
            temp_r3 = M2C_FIELD(var_r0, u8 *, 0);
            if (((temp_r3 & 0xE0) == 0xC0) && ((M2C_FIELD(var_r0, u8 *, 1) & 0xC0) == 0x80)) {
                var_r0 += 2;
            } else if (((temp_r3 & 0xF0) == 0xE0) && ((M2C_FIELD(var_r0, u8 *, 1) & 0xC0) == 0x80) && ((M2C_FIELD(var_r0, u8 *, 2) & 0xC0) == 0x80)) {
                var_r0 += 3;
            } else {
                var_r0 += 1;
            }
            var_r2 += 1;
        } while (*var_r0 != 0);
    }
    return var_r2;
}

s16 * main_02053cf8_usa_m2c_abi_sweep_sp2p4_natural(u8 *arg0) {
    s16 *temp_r0;

    if (arg0 == NULL) {
        return NULL;
    }
    temp_r0 = gsimalloc((target_02053c7c() + 1) * 2);
    target_02053c58(arg0, temp_r0);
    return temp_r0;
}

