/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetObjectCapacitySprite_021ff348 ov017_021ff348_usa_m2c_stackargs_sweep_sp2p4_byte
#define SetFrameCopySprite_021ff414 ov017_021ff414_usa_m2c_stackargs_sweep_sp2p4_byte
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern u64 target_020b3f68_pair();
s32 _s32_div_f(s32, s32);
void SetSpriteAnimationIndex(void *, s16);
void SetControlVisibility(void *, s32);

void SetObjectCapacitySprite_021ff348(void *arg0, u32 arg1) {
    s32 var_r1;
    s32 var_r1_2;

    SetSpriteAnimationIndex(((void *)arg0) + 0xAC28, (s16) (SECOND_REG(target_020b3f68_pair((s32) arg1, 0xA)) + 0xA9));
    SetSpriteAnimationIndex(((void *)arg0) + 0xAD98, (s16) (SECOND_REG(target_020b3f68_pair(_s32_div_f((s32) arg1, 0xA), 0xA)) + 0xA9));
    SetSpriteAnimationIndex(((void *)arg0) + 0xAF08, (s16) (SECOND_REG(target_020b3f68_pair(_s32_div_f((s32) arg1, 0x64), 0xA)) + 0xA9));
    SetControlVisibility(((void *)arg0) + 0xAB60, 1);
    if ((s32) arg1 >= 0xA) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    SetControlVisibility(((void *)arg0) + 0xACD0, var_r1);
    if ((s32) arg1 >= 0x64) {
        var_r1_2 = 1;
    } else {
        var_r1_2 = 0;
    }
    SetControlVisibility(((void *)arg0) + 0xAE40, var_r1_2);
}

void SetFrameCopySprite_021ff414(void *arg0, s32 arg1) {
    s32 var_r1;
    s32 var_r1_2;

    SetSpriteAnimationIndex(((void *)arg0) + 0xAC28, (s16) (SECOND_REG(target_020b3f68_pair(arg1, 0xA)) + 0xB3));
    SetSpriteAnimationIndex(((void *)arg0) + 0xAD98, (s16) (SECOND_REG(target_020b3f68_pair(_s32_div_f(arg1, 0xA), 0xA)) + 0xB3));
    SetSpriteAnimationIndex(((void *)arg0) + 0xAF08, (s16) (SECOND_REG(target_020b3f68_pair(_s32_div_f(arg1, 0x64), 0xA)) + 0xB3));
    SetControlVisibility(((void *)arg0) + 0xAB60, 1);
    if (arg1 >= 0xA) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    SetControlVisibility(((void *)arg0) + 0xACD0, var_r1);
    if (arg1 >= 0x64) {
        var_r1_2 = 1;
    } else {
        var_r1_2 = 0;
    }
    SetControlVisibility(((void *)arg0) + 0xAE40, var_r1_2);
}

