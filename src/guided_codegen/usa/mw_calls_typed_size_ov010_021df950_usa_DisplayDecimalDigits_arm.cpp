/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DisplayDecimalDigits ov010_021df950_usa_DisplayDecimalDigits
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
/* NAMES END */
typedef unsigned char u8;
struct Digit {
  u8 before[200], animation[168];
};
extern "C" {
void SetControlVisibility(Digit *, int), SetSpriteAnimationIndex(u8 *, short);
}

extern "C" void DisplayDecimalDigits(u8 *scene,
                                                        unsigned value,
                                                        int digits, int first) {
  Digit *ones = ((Digit *)(scene + 0x297c)) + first;
  SetControlVisibility(ones, 1);
  SetSpriteAnimationIndex(ones->animation, value % 10 + 173);
  for (int i = 1; i < digits; i++) {
    unsigned power = 1;
    for (int n = 0; n < i; n++)
      power *= 10;
    if (value < power) {
      SetControlVisibility(((Digit *)(scene + 0x297c)) + (first + i), 0);
    } else {
      Digit *digit = ((Digit *)(scene + 0x297c)) + (first + i);
      SetControlVisibility(digit, 1);
      SetSpriteAnimationIndex(digit->animation, value / power % 10 + 173);
    }
  }
}
