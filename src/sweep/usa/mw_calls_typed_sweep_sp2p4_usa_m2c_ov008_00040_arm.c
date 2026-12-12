/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowIndexedSpriteFrame_021e2ad4 ov008_021e2ad4_usa_m2c_sweep_sp2p4_byte
#define SetSpriteAnimationIndex target_0200aa2c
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 SetSpriteAnimationIndex();
extern s32 target_021a2bf0;

void ShowIndexedSpriteFrame_021e2ad4(void *arg0) {
    if (target_021a2bf0 == 0) {
        return;
    }
    SetSpriteAnimationIndex(((void *)arg0) + 0x24714, (s16) (target_021a2bf0 + 0x51));
    M2C_FIELD(arg0, u8 *, 0x24678) = (u8) ((M2C_FIELD(arg0, u8 *, 0x24678) & ~1) | 1);
}

