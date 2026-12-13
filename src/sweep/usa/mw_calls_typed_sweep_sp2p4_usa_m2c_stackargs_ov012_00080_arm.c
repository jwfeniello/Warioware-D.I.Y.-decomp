/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowArtCapacityDigits ov012_021e87d4_usa_m2c_stackargs_sweep_sp2p4_byte
#define ShowArtCapacityDigitsAlt ov012_021e88a0_usa_m2c_stackargs_sweep_sp2p4_byte
#define _s32_div_f target_020b3f68
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned long long u64;
#include "wwdiy/microgame_maker.h"

/* The digits come from the runtime division helper _s32_div_f, which
 * returns the quotient in r0 and the remainder in r1; REMAINDER reads r1.
 * Plain / and % compile to other code here. */
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
extern u64 target_020b3f68_pair();
s32 _s32_div_f(s32, s32);
#define REMAINDER(a, b) SECOND_REG(target_020b3f68_pair((a), (b)))
void SetSpriteAnimationIndex(void *, s16);
void SetControlVisibility(void *, s32);

/* Shows a number of up to three digits on capacityDigits, each digit as
 * sprite animation `first` + digit, hiding the leading zeros. */
#define SHOW_DIGITS(scene, value, first) \
    SetSpriteAnimationIndex((scene)->capacityDigits[CAPACITY_ONES].image, (s16) (REMAINDER(value, 10) + (first))); \
    SetSpriteAnimationIndex((scene)->capacityDigits[CAPACITY_TENS].image, (s16) (REMAINDER(_s32_div_f(value, 10), 10) + (first))); \
    SetSpriteAnimationIndex((scene)->capacityDigits[CAPACITY_HUNDREDS].image, (s16) (REMAINDER(_s32_div_f(value, 100), 10) + (first))); \
    SetControlVisibility(&(scene)->capacityDigits[CAPACITY_ONES], 1); \
    if ((value) >= 10) { \
        shown = 1; \
    } else { \
        shown = 0; \
    } \
    SetControlVisibility(&(scene)->capacityDigits[CAPACITY_TENS], shown); \
    if ((value) >= 100) { \
        shownHundreds = 1; \
    } else { \
        shownHundreds = 0; \
    } \
    SetControlVisibility(&(scene)->capacityDigits[CAPACITY_HUNDREDS], shownHundreds)

/* Shows the free art capacity in the capacity digits. */
void ShowArtCapacityDigits(MicrogameMaker *scene, u32 capacity) {
    s32 shown;
    s32 shownHundreds;

    SHOW_DIGITS(scene, (s32) capacity, CAPACITY_DIGIT_ANIMATION);
}

/* The same with the second digit set (animations 0xA7 + digit). */
void ShowArtCapacityDigitsAlt(MicrogameMaker *scene, s32 value) {
    s32 shown;
    s32 shownHundreds;

    SHOW_DIGITS(scene, value, CAPACITY_PREVIEW_DIGIT_ANIMATION);
}
