/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetPreviewPlaybackTimedAnimation ov013_021e1e60_usa_m2c_abi_sweep_sp2p4_natural
#define PickRandomSceneVariant_021e20ac ov013_021e20ac_usa_m2c_abi_sweep_sp2p4_natural
#define SetSpriteAnimationIndex target_0200aa2c
#define _s32_div_f target_020b3f68
#define gRandom target_01ffe200
#define gSaveManagerHigh target_021cad24
#define NextMicrogameRandomValue target_01ff8024
#define ComputeTimedDuration target_021e1f3c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))

M2C_UNK SetSpriteAnimationIndex();
extern M2C_UNK gRandom;
extern M2C_UNK target_021a2cd4;
extern M2C_UNK gSaveManagerHigh;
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
    if (M2C_FIELD(M2C_FIELD(&gSaveManagerHigh, void **, 0xB2C), u8 *, 0x102) == 0) {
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
    return SECOND_REG(target_020b4174_pair(NextMicrogameRandomValue(&gRandom), 3)) + 5;
}

