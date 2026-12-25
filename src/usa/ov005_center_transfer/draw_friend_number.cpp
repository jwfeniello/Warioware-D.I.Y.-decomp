#include "wwdiy/center_exchange.h"
extern "C" {
void SetControlVisibility(MenuSprite *, int), SetSpriteAnimationIndex(void *, short);
}
#pragma always_inline on
#define ANIM_DIGIT_0 34
/* friendNumbers' sprites are laid out for the wide list. */
#define WIDE_LIST_X 128
#define NARROW_LIST_X 96

static inline void ShowDigit(MenuSprite *sprite, long x, int digit) {
  SetControlVisibility(sprite, 1);
  sprite->x = x;
  SetSpriteAnimationIndex(&sprite->image, digit + ANIM_DIGIT_0);
}

/* Draws a friend's number (index + 1, 1-50) in front of the name: one digit
 * or two. */
extern "C" void DrawFriendNumber(CenterScene *scene, int row, unsigned index, int wide) {
  int offset = (wide ? WIDE_LIST_X : NARROW_LIST_X) - WIDE_LIST_X;
  if (index + 1 < 10) {
    ShowDigit(&scene->friendNumbers[row][0], offset + 86, index + 1);
    SetControlVisibility(&scene->friendNumbers[row][1], 0);
  } else {
    long x = offset + 84;
    ShowDigit(&scene->friendNumbers[row][0], x, (index + 1) / 10);
    ShowDigit(&scene->friendNumbers[row][1], x + 4, (index + 1) % 10);
  }
}
