/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MemFill32_0209561c target_0209561c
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
extern M2C_UNK target_02252a08;
void MemFill32_0209561c(u32, s32, u32);

void ov030_02219cb4_usa_m2c_consensus_abi_sweep_sp2p4_natural(s32 arg0, u8 arg1, s32 arg2) {
    M2C_UNK (*temp_r3)(u8, s32, s32);

    if (M2C_FIELD(&target_02252a08, void **, 0xC) == NULL) {
        return;
    }
    MemFill32_0209561c((arg1 * 0xC) + arg0, 0, 0xCU);
    temp_r3 = M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), M2C_UNK (**)(u8, s32, s32), 0x3C);
    if (temp_r3 == NULL) {
        return;
    }
    temp_r3(arg1, arg2, M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x40));
}

