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
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
s16 target_0200eed4(void *);
s16 target_0200eeec(void *);
void target_0200f084(void *, s16, s32, u16, u8);

void main_0200f2cc_usa_m2c_consensus_sweep_sp2p4_natural(void *arg0, s16 arg1, s16 arg2, u16 arg3, s32 arg4, s32 arg5, s32 arg6) {
    s16 temp_r5;

    M2C_FIELD(arg0, s32 *, 0x58) = arg4;
    M2C_FIELD(arg0, s32 *, 0xB4) = arg5;
    M2C_FIELD(arg0, s32 *, 0xB8) = arg6;
    temp_r5 = target_0200eed4(arg0);
    target_0200f084(arg0, (s16) (arg1 + temp_r5), (s32) (s16) (arg2 + target_0200eeec(arg0)), arg3, 2U);
    M2C_FIELD(arg0, u8 *, 0x2C) = (u8) ((M2C_FIELD(arg0, u8 *, 0x2C) & ~1) | 1);
}

