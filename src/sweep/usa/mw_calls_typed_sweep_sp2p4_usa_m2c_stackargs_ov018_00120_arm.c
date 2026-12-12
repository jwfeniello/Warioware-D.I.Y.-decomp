/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetBarSpriteAndPosition ov018_021eb22c_usa_m2c_stackargs_sweep_sp2p4_byte
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef unsigned long long u64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))

extern u64 target_020b3f68_pair();
void SetSpriteAnimationIndex(void *, s16);
void SetControlVisibility(void *, s32);

void SetBarSpriteAndPosition(void *arg0, s32 arg1) {
    SetSpriteAnimationIndex(((void *)arg0) + 0x21E64, (s16) (SECOND_REG(target_020b3f68_pair(arg1 + 7, 0xC)) + 0x124));
    SetControlVisibility(((void *)arg0) + 0x21D9C, 1);
    M2C_FIELD(arg0, s16 *, 0x21DB0) = (s16) (M2C_FIELD(arg0, s16 *, 0xAFC8) + M2C_FIELD(M2C_FIELD(arg0, void **, 0x2B758), s16 *, 0x14));
    M2C_FIELD(arg0, s16 *, 0x21DB2) = (s16) (M2C_FIELD(arg0, s16 *, 0xAFCA) + M2C_FIELD(M2C_FIELD(arg0, void **, 0x2B758), s16 *, 0x16));
}

