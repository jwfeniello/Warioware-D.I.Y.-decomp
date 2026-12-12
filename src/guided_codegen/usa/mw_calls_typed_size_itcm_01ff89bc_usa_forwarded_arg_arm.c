/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetCanvasPixel itcm_01ff89bc_usa_forwarded_arg
#define GetTilePixelAddress target_020080c8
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


u8 * GetTilePixelAddress();

void SetCanvasPixel(void *arg0, s32 arg1, s32 arg2, u8 arg3) {
    u8 temp_r1;
    volatile u8 *temp_r0;

    if (arg1 < (s32) M2C_FIELD(arg0, s32 *, 0x18)) {
        return;
    }
    if (arg1 >= (s32) M2C_FIELD(arg0, s32 *, 0x1C)) {
        return;
    }
    if (arg2 < (s32) M2C_FIELD(arg0, s32 *, 0x20)) {
        return;
    }
    if (arg2 >= (s32) M2C_FIELD(arg0, s32 *, 0x24)) {
        return;
    }
    temp_r0 = GetTilePixelAddress(arg0, arg1);
    if (M2C_FIELD(arg0, u16 *, 0x14) == 0) {
        temp_r1 = *temp_r0;
        if (arg1 & 1) {
            *temp_r0 = (temp_r1 & 0xF) + (arg3 * 0x10);
        } else {
            *temp_r0 = (temp_r1 & 0xF0) + arg3;
        }
        return;
    }
    *temp_r0 = arg3;
}
