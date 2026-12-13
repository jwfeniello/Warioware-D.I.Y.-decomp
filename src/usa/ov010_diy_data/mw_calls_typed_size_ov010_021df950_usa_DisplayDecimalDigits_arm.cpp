/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DisplayDecimalDigits ov010_021df950_usa_DisplayDecimalDigits
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
/* NAMES END */
#include "wwdiy/diy_data.h"
extern "C" {
void SetControlVisibility(MenuSprite *, int), SetSpriteAnimationIndex(unsigned char *, short);
}

/* Shows `value` in statDigits[first ... first + digits - 1], ones first
 * (enum DiyDataStat): each digit sprite shows DIY_DATA_ANIM_STAT_DIGIT +
 * the digit; digits above the number's highest one are hidden, the ones
 * digit is always shown. */
extern "C" void DisplayDecimalDigits(DiyData *data, unsigned value, int digits, int first) {
  MenuSprite *ones = data->statDigits + first;
  SetControlVisibility(ones, 1);
  SetSpriteAnimationIndex(ones->image, value % DIY_DATA_DIGIT_BASE + DIY_DATA_ANIM_STAT_DIGIT);
  for (int i = 1; i < digits; i++) {
    unsigned power = 1;
    for (int n = 0; n < i; n++)
      power *= DIY_DATA_DIGIT_BASE;
    if (value < power) {
      SetControlVisibility(data->statDigits + (first + i), 0);
    } else {
      MenuSprite *digit = data->statDigits + (first + i);
      SetControlVisibility(digit, 1);
      SetSpriteAnimationIndex(digit->image, value / power % DIY_DATA_DIGIT_BASE + DIY_DATA_ANIM_STAT_DIGIT);
    }
  }
}
