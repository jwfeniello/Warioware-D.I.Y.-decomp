/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsRecordSlotUsed ov014_021e2330_usa_m2c_stackargs_sweep_sp2p4_byte
#define PickRandomSceneVariant_021e268c ov014_021e268c_usa_m2c_stackargs_sweep_sp2p4_natural
#define NextMicrogameRandomValue target_01ff8024
#define IsPaintLayerNonEmpty target_02032224
#define RuntimeU32Div target_020b4174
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
extern M2C_UNK target_01ffe200;
extern M2C_UNK target_021a2cd4;
extern u64 target_020b4174_pair();
s32 NextMicrogameRandomValue(void *);
s32 IsPaintLayerNonEmpty(void *, M2C_UNK *);
s32 RuntimeU32Div(s32, s32);

s32 IsRecordSlotUsed(void *arg0, s32 *arg1, s32 arg2) {
    if (arg1 == NULL) {
        return 0;
    }
    if (IsPaintLayerNonEmpty(arg1, (s32 *) arg2) != 0) {
        return 1;
    }
    if (M2C_FIELD((((void *)arg1) + arg2), u8 *, 0x3100) != 0) {
        return 1;
    }
    return 0;
}

s32 PickRandomSceneVariant_021e268c(void) {
    if ((u32) M2C_FIELD(&target_021a2cd4, u32 *, 0x18) <= 0x1A5E0U) {
        return 2;
    }
    return SECOND_REG(target_020b4174_pair(NextMicrogameRandomValue(&target_01ffe200), 3)) + 5;
}

