/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClampKeyboardValues main_0203d36c_usa_scoped_locals_v0
#define ClampU8 target_0203d480
#define ClampU32 target_0203d49c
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


void ClampU8();
void ClampU32();

typedef struct { u8 low:4; u8 big:1; u8 hi:1; u8 rest:2; } Bits;
void ClampKeyboardValues(void *arg0, void *arg1, s32 arg2) {
    u32 sp4;
    u32 sp0;
    s32 var_r0;

    sp4 = (u32) M2C_FIELD(arg1, u8 *, 0xA6);
    sp0 = (u32) M2C_FIELD(arg1, u8 *, 0xA7);
    if (arg2 == 2) {
        sp4 = 0;
    }
    M2C_FIELD(arg0, u8 *, 0x170) = (u8) M2C_FIELD(arg1, u8 *, 0xA8);
    M2C_FIELD(arg0, u8 *, 0x171) = (u8) M2C_FIELD(arg1, u8 *, 0xA9);
    if (sp4 >= 8U) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    M2C_FIELD(arg0, u8 *, 0x172) = (u8) ((M2C_FIELD(arg0, u8 *, 0x172) & ~0x10) | ((u32) (var_r0 << 0x1F) >> 0x1B));
    ClampU32(&sp4, 0U, 7U);
    ClampU8(arg0 + 0x170, 0U, 7U);
    ClampU32(&sp0, 0U, 7U);
    ClampU8(arg0 + 0x171, 0U, 7U);
    if (((Bits *)((u8 *)arg0 + 0x172))->hi) {
        M2C_FIELD(arg0, s16 *, 0xC8) = 0x11A;
        return;
    }
    if (((Bits *)((u8 *)arg0 + 0x172))->big) {
        M2C_FIELD(arg0, s16 *, 0xC8) = 0x119;
        return;
    }
    M2C_FIELD(arg0, s16 *, 0xC8) = (s16) (((sp0 + (sp4 * 8)) * 2) + 9 + (M2C_FIELD(arg0, u8 *, 0x170) == M2C_FIELD(arg0, u8 *, 0x171) ? 1 : 0) + (arg2 << 7));
}
