/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetMicrogameRuntime itcm_01ff9ccc_usa_m2c_stackargs_sweep_sp2p4_natural_o2p
#define SeedMicrogameRandomState target_01ff813c
#define ResetMicrogameObjectState target_01ff90e4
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
void SeedMicrogameRandomState(void *, s32);
void ResetMicrogameObjectState(void *);

void ResetMicrogameRuntime(void *arg0, s32 arg1) {
    s32 var_r2;
    s32 var_r7;
    void *temp_r0;

    var_r7 = 0;
    M2C_FIELD(arg0, s8 *, 0x26) = 0;
    M2C_FIELD(arg0, s8 *, 0x27) = 0;
    M2C_FIELD(arg0, s8 *, 0x28) = 0;
    M2C_FIELD(arg0, s8 *, 0x29) = 0;
    M2C_FIELD(arg0, s32 *, 0x2C) = 0;
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
    M2C_FIELD(arg0, s32 *, 0x34) = 0;
    M2C_FIELD(arg0, s32 *, 0x38) = 0;
    do {
        ResetMicrogameObjectState((void *) ((var_r7 * 0x2A14) + (s32) (arg0 + 0x50)));
        var_r7 += 1;
    } while (var_r7 < 0xF);
    SeedMicrogameRandomState(arg0 + 0x2779C, arg1);
    var_r2 = 0;
    M2C_FIELD(arg0, s32 *, 0x277C0) = 0;
    do {
        temp_r0 = arg0 + (var_r2 * 4);
        M2C_FIELD(temp_r0, s32 *, 0x277C4) = 0;
        var_r2 += 1;
        M2C_FIELD(temp_r0, s32 *, 0x277E4) = 0;
    } while (var_r2 < 8);
}

