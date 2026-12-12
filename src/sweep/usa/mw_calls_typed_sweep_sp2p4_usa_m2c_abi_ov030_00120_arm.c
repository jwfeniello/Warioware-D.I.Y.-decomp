/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WakeThreadIfNotDone target_020933e0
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
M2C_UNK WakeThreadIfNotDone();
M2C_UNK target_0220ff60();
extern s32 target_02211430();
extern s8 *target_02252768;

void ov030_02212738_usa_m2c_abi_sweep_sp2p4_natural(void) {
    if (M2C_FIELD(&target_02252768, s8 **, 0) == NULL) {
        return;
    }
    if (M2C_FIELD(&target_02252768, s32 *, 0x14) != 0) {
        target_02211430();
    }
    target_0220ff60();
    if (M2C_FIELD(M2C_FIELD(&target_02252768, s8 **, 0), s32 *, 0x1188) != 0) {
        WakeThreadIfNotDone(M2C_FIELD(&target_02252768, s8 **, 0) + 0x111C);
    }
    M2C_FIELD(M2C_FIELD(&target_02252768, s8 **, 0), s32 *, 0x1004) = -7;
}

