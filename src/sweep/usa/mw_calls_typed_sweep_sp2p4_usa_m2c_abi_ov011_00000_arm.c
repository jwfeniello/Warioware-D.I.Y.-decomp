/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetRecordSpriteAnimation ov011_021e16f4_usa_m2c_abi_sweep_sp2p4_byte
#define SetSpriteAnimationIndex target_0200aa2c
#define _s32_div_f target_020b3f68
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))

M2C_UNK SetSpriteAnimationIndex();
extern u64 target_020b3f68_pair();
s32 _s32_div_f();

void SetRecordSpriteAnimation(void *arg0) {
    SetSpriteAnimationIndex(((void *)arg0) + 0x12104, (s16) (SECOND_REG(target_020b3f68_pair(_s32_div_f(M2C_FIELD(arg0, s32 *, 0x14B84), 0x64), 0xA)) + 8));
    SetSpriteAnimationIndex(((void *)arg0) + 0x12274, (s16) (SECOND_REG(target_020b3f68_pair(_s32_div_f(M2C_FIELD(arg0, s32 *, 0x14B84), 0xA), 0xA)) + 8));
    SetSpriteAnimationIndex(((void *)arg0) + 0x123E4, (s16) (SECOND_REG(target_020b3f68_pair(M2C_FIELD(arg0, s32 *, 0x14B84), 0xA)) + 8));
}

