/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetFrameSpriteAnimation ov022_021eb0ec_usa_m2c_abi_sweep_sp2p4_byte
#define SetSpriteAnimationIndex target_0200aa2c
#define _s32_div_f target_020b3f68
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))

M2C_UNK SetSpriteAnimationIndex();
extern u64 target_020b3f68_pair();
u32 _s32_div_f();

void SetFrameSpriteAnimation(void *arg0, s32 arg1) {
    SetSpriteAnimationIndex(((void *)arg0) + 0x42DFC, (s16) (SECOND_REG(target_020b3f68_pair((s32) _s32_div_f(arg1, 0x64), 0xA)) + 2));
    SetSpriteAnimationIndex(((void *)arg0) + 0x42F6C, (s16) (SECOND_REG(target_020b3f68_pair((s32) _s32_div_f(arg1, 0xA), 0xA)) + 2));
    SetSpriteAnimationIndex(((void *)arg0) + 0x430DC, (s16) (SECOND_REG(target_020b3f68_pair(arg1, 0xA)) + 2));
}

