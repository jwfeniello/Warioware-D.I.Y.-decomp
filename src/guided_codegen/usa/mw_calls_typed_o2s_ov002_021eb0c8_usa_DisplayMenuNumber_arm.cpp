/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DisplayMenuNumber ov002_021eb0c8_usa_DisplayMenuNumber
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define _s32_div_f target_020b3f68
/* NAMES END */
typedef unsigned char u8;
extern "C" {
void SetControlVisibility(u8 *, int), SetEntryAnimation(u8 *, int, int);
int _s32_div_f(int, int);
}

#define DIGIT_SPRITE_SIZE 368            /* sizeof(MenuSprite), wwdiy/menu_ui.h */

/* Shows `number` on `digits` consecutive digit sprites (MenuSprite) from
 * `sprites`, most significant first: leading zeros are hidden (the last
 * digit always shows), each digit is a frame of animation 0. For -1 all
 * but the last sprite are hidden and the last shows animation 1 (probably
 * a dash). The scene is not used. */
extern "C" void DisplayMenuNumber(void *scene, u8 *sprites, int digits, int number) {
  int started, divisor, last;
  if (number != -1) {
    divisor = 1;
    started = 0;
    for (int i = 1; i < digits; i++)
      divisor *= 10;
    for (int i = 0; i < digits; i++) {
      int digit = _s32_div_f(number, divisor);
      if (digit || started || divisor == 1) {
        started = 1;
        SetControlVisibility(sprites + i * DIGIT_SPRITE_SIZE, 1);
        SetEntryAnimation(sprites + i * DIGIT_SPRITE_SIZE, 0, digit);
      } else
        SetControlVisibility(sprites + i * DIGIT_SPRITE_SIZE, 0);
      number -= digit * divisor;
      divisor = _s32_div_f(divisor, 10);
    }
    return;
  }
  /* `divisor` is reused here as the index of the last sprite. */
  divisor = digits - 1;
  for (last = 0; last < divisor; last++)
    SetControlVisibility(sprites + last * DIGIT_SPRITE_SIZE, 0);
  SetControlVisibility(sprites + divisor * DIGIT_SPRITE_SIZE, 1);
  SetEntryAnimation(sprites + divisor * DIGIT_SPRITE_SIZE, 1, 0);
}
