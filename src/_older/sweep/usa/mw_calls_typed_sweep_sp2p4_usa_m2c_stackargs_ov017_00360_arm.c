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
typedef short s16;
typedef unsigned char u8;
typedef unsigned long long u64;
#include "wwdiy/graphics_editor.h"

/* The digits are taken with explicit calls to the division routine
 * (_s32_div_f): "/" and "%" by a constant compile to multiplications. The
 * routine returns the remainder in r1; target_020b3f68_pair is the same
 * routine declared to return both registers. */
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
#define REMAINDER(a, b) SECOND_REG(target_020b3f68_pair((a), (b)))

void SetSpriteAnimationIndex(void *, s16);
void SetControlVisibility(void *, s32);
extern u64 target_020b3f68_pair();
s32 _s32_div_f(s32, s32);

/* Shows value (0-999) with the three digit sprites, digit animations from
 * 0xA9; leading zeros are hidden. */
void SetObjectCapacitySprite_021ff348(GraphicsObjectMenu *menu, s32 value) {
    SetSpriteAnimationIndex(menu->digits[1].image, (s16) (REMAINDER(value, 10) + 0xA9));
    SetSpriteAnimationIndex(menu->digits[2].image, (s16) (REMAINDER(_s32_div_f(value, 10), 10) + 0xA9));
    SetSpriteAnimationIndex(menu->digits[3].image, (s16) (REMAINDER(_s32_div_f(value, 100), 10) + 0xA9));
    SetControlVisibility(&menu->digits[1], 1);
    SetControlVisibility(&menu->digits[2], value >= 10);
    SetControlVisibility(&menu->digits[3], value >= 100);
}

/* The same with the second digit style (animations from 0xB3). */
void SetFrameCopySprite_021ff414(GraphicsObjectMenu *menu, s32 value) {
    SetSpriteAnimationIndex(menu->digits[1].image, (s16) (REMAINDER(value, 10) + 0xB3));
    SetSpriteAnimationIndex(menu->digits[2].image, (s16) (REMAINDER(_s32_div_f(value, 10), 10) + 0xB3));
    SetSpriteAnimationIndex(menu->digits[3].image, (s16) (REMAINDER(_s32_div_f(value, 100), 10) + 0xB3));
    SetControlVisibility(&menu->digits[1], 1);
    SetControlVisibility(&menu->digits[2], value >= 10);
    SetControlVisibility(&menu->digits[3], value >= 100);
}
