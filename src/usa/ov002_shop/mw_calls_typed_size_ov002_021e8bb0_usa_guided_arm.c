/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawDateDigits ov002_021e8bb0_usa_guided
#define _s32_div_f target_020b3f68_a2
#define SetControlVisibility target_0200ea20_a2
#define SetEntryAnimation target_02011960_a3
#define RuntimeU32Div target_020b4174_a2
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned long long u64;

/* The runtime's division helpers return the quotient in the low word and
 * the remainder in the high word. */
extern u64 _s32_div_f(s32, s32);
extern u64 RuntimeU32Div(u32, u32);
extern void SetControlVisibility(void *, s32);
extern void SetEntryAnimation(void *, s32, s32);

#define DIGIT_SPRITE_SIZE 0x170  /* sizeof(MenuSprite), wwdiy/menu_ui.h */
#define DIGIT(i) ((void *) (((int) digits) + (i) * DIGIT_SPRITE_SIZE))

/* Shows a date on six digit sprites, digits[0]-[5]: the two digits of
 * `year`, then `month` and `day`, whose tens digit is hidden when it is 0,
 * each digit as the frame of animation 0. Then places digit i at x xs[i].
 * Does nothing without sprites or positions. The scene is not used. The
 * sprites are addressed as integers (DIGIT), as the matched code was
 * written. */
void DrawDateDigits(void *scene, void *year, void *month, void *day, void *digits, int xs)
{
  int next;
  int offset;
  int index;
  u64 result;
  if ((digits == ((void *) 0x0)) || (xs == 0))
  {
    return;
  }
  SetControlVisibility(digits, 1);
  result = _s32_div_f((int) year, 10);
  SetEntryAnimation(digits, 0, (int) result);
  SetControlVisibility(DIGIT(1), 1);
  result = _s32_div_f((int) year, 10);
  SetEntryAnimation(DIGIT(1), 0, (int) (result >> 0x20));
  result = RuntimeU32Div((u32) month, 10);
  SetControlVisibility(DIGIT(2), (u32) (((int) result) != 0));
  result = _s32_div_f((int) month, 10);
  SetEntryAnimation(DIGIT(2), 0, (int) result);
  SetControlVisibility(DIGIT(3), 1);
  result = _s32_div_f((int) month, 10);
  SetEntryAnimation(DIGIT(3), 0, (int) (result >> 0x20));
  result = RuntimeU32Div((u32) day, 10);
  SetControlVisibility(DIGIT(4), (u32) (((int) result) != 0));
  result = _s32_div_f((int) day, 10);
  SetEntryAnimation(DIGIT(4), 0, (int) result);
  SetControlVisibility(DIGIT(5), 1);
  result = _s32_div_f((int) day, 10);
  SetEntryAnimation(DIGIT(5), 0, (int) (result >> 0x20));
  next = 0;
  do
  {
    /* digits[i].x (MenuSprite offset 0x14) = xs[i] */
    offset = next;
    offset = offset * DIGIT_SPRITE_SIZE;
    index = next * 2;
    next = next + 1;
    *((s16 *) ((((int) digits) + offset) + 0x14)) = *((s16 *) (xs + index));
  }
  while (next < 6);
  return;
}
