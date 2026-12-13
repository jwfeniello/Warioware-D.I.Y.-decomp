/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateResultsSpriteAnimation ov024_021eef68_usa_m2c_stackargs_sweep_sp2p4_byte
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define _s32_div_f target_020b3f68
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned long long u64;
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))

extern u64 target_020b3f68_pair();
s32 _s32_div_f(s32, s32);
void SetSpriteAnimationIndex(void *, s16);
void SetControlVisibility(void *, s32);

void UpdateResultsSpriteAnimation(void *arg0, s32 arg1) {
    SetSpriteAnimationIndex(((void *)arg0) + 0x42E30, (s16) (SECOND_REG(target_020b3f68_pair(_s32_div_f(arg1, 0x64), 0xA)) + 0xD));
    SetSpriteAnimationIndex(((void *)arg0) + 0x42FA0, (s16) (SECOND_REG(target_020b3f68_pair(_s32_div_f(arg1, 0xA), 0xA)) + 0xD));
    SetSpriteAnimationIndex(((void *)arg0) + 0x43110, (s16) (SECOND_REG(target_020b3f68_pair(arg1, 0xA)) + 0xD));
    if (arg1 < 0x64) {
        SetControlVisibility(((void *)arg0) + 0x42D68, 0);
    } else {
        SetControlVisibility(((void *)arg0) + 0x42D68, 1);
    }
    if (arg1 < 0xA) {
        SetControlVisibility(((void *)arg0) + 0x42ED8, 0);
    } else {
        SetControlVisibility(((void *)arg0) + 0x42ED8, 1);
    }
    SetControlVisibility(((void *)arg0) + 0x43048, 1);
}

