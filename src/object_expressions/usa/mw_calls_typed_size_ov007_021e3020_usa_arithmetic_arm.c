/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSceneControlsVisibility_021e3020 ov007_021e3020_usa_arithmetic
#define SetControlVisibility target_0200ea20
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


M2C_UNK SetControlVisibility();

void SetSceneControlsVisibility_021e3020(s32 arg0) {
    s32 temp_r0_2;
    s32 temp_r1;
    s32 temp_r6;
    s32 var_r7;
    s32 var_r8;
    void *temp_r0;

    var_r7 = 0;
    do {
        temp_r0 = arg0 + (var_r7 * 4);
        var_r8 = 0;
loop_2:
        temp_r1 = var_r8 + (var_r7 * 4);
        if (var_r8 < (s32) (((s32) M2C_FIELD(temp_r0, s32 *, 0x11F40) >> 0xC) + 1)) {
            SetControlVisibility((temp_r1 * 0x170) + (arg0 + 0xCC14), 1);
        } else {
            SetControlVisibility((temp_r1 * 0x170) + (arg0 + 0xCC14), 0);
        }
        var_r8 += 1;
        if (var_r8 < 4) {
            goto loop_2;
        }
        var_r7 += 1;
        temp_r0_2 = M2C_FIELD(temp_r0, s32 *, 0x11F40) - 0x400;
        M2C_FIELD(temp_r0, s32 *, 0x11F40) = temp_r0_2;
        if (temp_r0_2 < 0) {
            M2C_FIELD(temp_r0, s32 *, 0x11F40) = 0;
        }
    } while (var_r7 < 5);
}

