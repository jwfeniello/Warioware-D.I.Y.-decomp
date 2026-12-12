/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RandomRangeInclusive_01ff8090 itcm_01ff8090_usa_m2c_consensus_abi_sweep_sp2p4_natural
#define RandomRangeInclusive_01ff80b4 itcm_01ff80b4_usa_m2c_consensus_abi_sweep_sp2p4_natural
#define NextMicrogameRandomValue target_01ff8024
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
extern u64 target_020b4174_pair();
s32 NextMicrogameRandomValue(void *);
s32 RuntimeU32Div(s32, s32);

s32 RandomRangeInclusive_01ff8090(s32 *arg0, s32 arg1, s32 arg2) {
    return arg1 + SECOND_REG(target_020b4174_pair(NextMicrogameRandomValue(arg0), (arg2 - arg1) + 1));
}

s32 RandomRangeInclusive_01ff80b4(s32 *arg0, s32 arg1, s32 arg2) {
    return arg1 + SECOND_REG(target_020b4174_pair(NextMicrogameRandomValue(arg0), (arg2 - arg1) + 1));
}

