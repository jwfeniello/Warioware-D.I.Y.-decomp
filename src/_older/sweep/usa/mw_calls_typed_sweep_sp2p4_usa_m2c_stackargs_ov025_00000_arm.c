/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetScrollingSceneSpriteAnimation ov025_021ef538_usa_m2c_stackargs_sweep_sp2p4_byte
#define SetSpriteAnimationIndex target_0200aa2c
#define _s32_div_f target_020b3f68
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned long long u64;
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))

extern u64 target_020b3f68_pair();
s32 _s32_div_f(s32, s32);
void SetSpriteAnimationIndex(void *, s16);

void SetScrollingSceneSpriteAnimation(void *arg0, u16 arg1) {
    SetSpriteAnimationIndex(((void *)arg0) + 0x429D4, (s16) (SECOND_REG(target_020b3f68_pair(_s32_div_f((s32) arg1, 0x64), 0xA)) + 1));
    SetSpriteAnimationIndex(((void *)arg0) + 0x42B44, (s16) (SECOND_REG(target_020b3f68_pair(_s32_div_f((s32) arg1, 0xA), 0xA)) + 1));
    SetSpriteAnimationIndex(((void *)arg0) + 0x42CB4, (s16) (SECOND_REG(target_020b3f68_pair((s32) arg1, 0xA)) + 1));
}

