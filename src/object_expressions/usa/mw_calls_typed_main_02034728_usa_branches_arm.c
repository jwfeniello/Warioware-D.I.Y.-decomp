/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ComputeMusicPlaybackPosition main_02034728_usa_branches
#define _s32_div_f target_020b3f68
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


u16 _s32_div_f();

void ComputeMusicPlaybackPosition(void *arg0, s32 arg1) {
    s32 temp_r0;
    u16 temp_r0_2;

    M2C_FIELD(arg0, s8 *, 0x18) = 0;
    if (M2C_FIELD(arg0, s32 *, 0) != 0) {
        if (M2C_FIELD(arg0, s32 *, 0xC) & 1) {
            temp_r0 = M2C_FIELD(arg0, s32 *, 0x10);
            if (temp_r0 >= 0x5000) {
                M2C_FIELD(arg0, s8 *, 0x18) = 1;
                M2C_FIELD(arg0, s32 *, 0xC) = (s32) (M2C_FIELD(arg0, s32 *, 0xC) + 1);
                M2C_FIELD(arg0, s32 *, 0x10) = (s32) (M2C_FIELD(arg0, s32 *, 0x10) - 0x5000);
                M2C_FIELD(arg0, s32 *, 0) = (s32) M2C_FIELD(arg0, s32 *, 4);
            }
            if ((arg1 < 0) && ((s32) M2C_FIELD(arg0, s32 *, 0x10) < 0)) {
                M2C_FIELD(arg0, s8 *, 0x18) = 1;
                M2C_FIELD(arg0, s32 *, 0xC) = (s32) (M2C_FIELD(arg0, s32 *, 0xC) - 1);
                M2C_FIELD(arg0, s32 *, 0x10) = (s32) (M2C_FIELD(arg0, s32 *, 0x10) + 0xA000);
            }
        } else {
            temp_r0 = M2C_FIELD(arg0, s32 *, 0x10);
            if (temp_r0 >= 0xA000) {
                M2C_FIELD(arg0, s8 *, 0x18) = 1;
                M2C_FIELD(arg0, s32 *, 0xC) = (s32) (M2C_FIELD(arg0, s32 *, 0xC) + 1);
                M2C_FIELD(arg0, s32 *, 0x10) = (s32) (M2C_FIELD(arg0, s32 *, 0x10) - 0xA000);
            }
            if ((arg1 < 0) && ((s32) M2C_FIELD(arg0, s32 *, 0x10) < 0)) {
                M2C_FIELD(arg0, s8 *, 0x18) = 1;
                M2C_FIELD(arg0, s32 *, 0xC) = (s32) (M2C_FIELD(arg0, s32 *, 0xC) - 1);
                M2C_FIELD(arg0, s32 *, 0x10) = (s32) (M2C_FIELD(arg0, s32 *, 0x10) + 0x5000);
                M2C_FIELD(arg0, s32 *, 0) = (s32) M2C_FIELD(arg0, s32 *, 4);
            }
        }
    } else {
        if ((s32) M2C_FIELD(arg0, s32 *, 0x10) >= 0x7800) {
            M2C_FIELD(arg0, s8 *, 0x18) = 1;
            M2C_FIELD(arg0, s32 *, 0xC) = (s32) (M2C_FIELD(arg0, s32 *, 0xC) + 1);
            M2C_FIELD(arg0, s32 *, 0x10) = (s32) (M2C_FIELD(arg0, s32 *, 0x10) - 0x7800);
            if (!(M2C_FIELD(arg0, s32 *, 0xC) & 1)) {
                M2C_FIELD(arg0, s32 *, 0) = (s32) M2C_FIELD(arg0, s32 *, 4);
            }
        }
        if ((arg1 < 0) && ((s32) M2C_FIELD(arg0, s32 *, 0x10) < 0)) {
            M2C_FIELD(arg0, s8 *, 0x18) = 1;
            M2C_FIELD(arg0, s32 *, 0xC) = (s32) (M2C_FIELD(arg0, s32 *, 0xC) - 1);
            M2C_FIELD(arg0, s32 *, 0x10) = (s32) (M2C_FIELD(arg0, s32 *, 0x10) + 0x7800);
            if (M2C_FIELD(arg0, s32 *, 0xC) & 1) {
                M2C_FIELD(arg0, s32 *, 0) = (s32) M2C_FIELD(arg0, s32 *, 4);
            }
        }
    }
    temp_r0_2 = _s32_div_f(arg1 * M2C_FIELD(arg0, s32 *, 8), 0x78);
    M2C_FIELD(arg0, s32 *, 0x14) = (s32) (M2C_FIELD(arg0, s32 *, 0x14) + temp_r0_2);
    M2C_FIELD(arg0, s32 *, 0x10) = (s32) (M2C_FIELD(arg0, s32 *, 0x10) + temp_r0_2);
}

