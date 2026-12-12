/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetPreviewPlaybackTimedAnimation ov013_021e1e60_usa_m2c_abi_sweep_sp2p4_natural
#define PickRandomSceneVariant_021e20ac ov013_021e20ac_usa_m2c_abi_sweep_sp2p4_natural
#define SetSpriteAnimationIndex target_0200aa2c
#define _s32_div_f target_020b3f68
#define NextMicrogameRandomValue target_01ff8024
#define ComputeTimedDuration target_021e1f3c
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
M2C_UNK SetSpriteAnimationIndex();
M2C_UNK RuntimeU32Div();
extern M2C_UNK target_01ffe200;
extern M2C_UNK target_021a2cd4;
extern M2C_UNK target_021cad24;
extern u64 target_020b3f68_pair();
extern u64 target_020b4174_pair();
s32 NextMicrogameRandomValue();
s32 ComputeTimedDuration();
u16 _s32_div_f();

void SetPreviewPlaybackTimedAnimation(s32 arg0) {
    s16 temp_r4_2;
    s32 temp_r0;
    s32 temp_r4;

    temp_r0 = ComputeTimedDuration();
    temp_r4 = temp_r0;
    if (M2C_FIELD(M2C_FIELD(&target_021cad24, void **, 0xB2C), u8 *, 0x102) == 0) {
        SetSpriteAnimationIndex(arg0 + 0x7190, 0xD4);
        SetSpriteAnimationIndex(arg0 + 0x7300, 0xD4);
        SetSpriteAnimationIndex(arg0 + 0x7470, 0xD4);
        return;
    }
    SetSpriteAnimationIndex(arg0 + 0x7190, (s16) ((s16) _s32_div_f(temp_r0, 0x3C) + 0xCA));
    temp_r4_2 = (s16) SECOND_REG(target_020b3f68_pair(temp_r4, 0x3C));
    SetSpriteAnimationIndex(arg0 + 0x7300, (s16) (_s32_div_f((s32) temp_r4_2, 0xA) + 0xCA));
    SetSpriteAnimationIndex(arg0 + 0x7470, (s16) (SECOND_REG(target_020b3f68_pair((s32) temp_r4_2, 0xA)) + 0xCA));
}

s32 PickRandomSceneVariant_021e20ac(void) {
    if ((u32) M2C_FIELD(&target_021a2cd4, u32 *, 0x18) <= 0x1A5E0U) {
        return 1;
    }
    return SECOND_REG(target_020b4174_pair(NextMicrogameRandomValue(&target_01ffe200), 3)) + 5;
}

