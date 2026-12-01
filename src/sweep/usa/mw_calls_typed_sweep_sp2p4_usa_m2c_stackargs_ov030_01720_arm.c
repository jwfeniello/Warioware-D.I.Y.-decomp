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
extern s32 target_0224f114;
extern s32 target_022567fc;
s32 target_02249994(s32 **, s32 *, s32 *, s32 *, s32, M2C_UNK *);
s32 target_02249d3c(s32 *, s32);

s32 ov030_02249d9c_usa_m2c_stackargs_sweep_sp2p4_natural(s32 arg0) {
    s32 *outgoing_4;
    s32 outgoing_0;
    s32 *spC;
    s32 sp8;

    outgoing_0 = 0x80;
    outgoing_4 = 0;
    if (target_02249994(&spC, &sp8, &target_0224f114, &target_022567fc, outgoing_0, outgoing_4) == 0) {
        return 0;
    }
    M2C_FIELD(spC, s32 *, 4) = 1;
    M2C_FIELD(spC, s32 *, 0x10) = arg0;
    if (target_02249d3c(spC, sp8) != 0) {
        return 1;
    }
    return 0;
}

