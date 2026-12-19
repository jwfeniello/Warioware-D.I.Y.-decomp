/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawFriendNumber ov005_021fed60_usa_DisplayTransferEntryNumber
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
/* NAMES END */
#include "wwdiy/center_exchange.h"
typedef unsigned char u8;
extern "C" {
void SetControlVisibility(u8 *, int), SetSpriteAnimationIndex(u8 *, short);
}
/* friendNumbers[row][0] and [1]: the sprite, its x and its image. */
#define NUMBER_STRIDE 736
#define FIRST_DIGIT(scene, row) ((scene) + 0xa9a4 + (row) * NUMBER_STRIDE)
#define FIRST_X(scene, row) *(short *)((scene) + (row) * NUMBER_STRIDE + 0xa9b8)
#define SECOND_DIGIT(scene, row) ((scene) + 0xab14 + (row) * NUMBER_STRIDE)
#define SECOND_X(scene, row) *(short *)((scene) + (row) * NUMBER_STRIDE + 0xab28)
#define SPRITE_IMAGE_OFFSET 200
#define ANIM_DIGIT_0 34

/* Draws a friend's number (index + 1, 1-50) in front of the name: one digit
 * or two. */
extern "C" void DrawFriendNumber(u8 *scene, int row, unsigned index, int wide) {
  int offset = (wide ? 128 : 96) - 128;
  u8 *first = FIRST_DIGIT(scene, row);
  if (index + 1 < 10) {
    SetControlVisibility(first, 1);
    FIRST_X(scene, row) = offset + 86;
    SetSpriteAnimationIndex(first + SPRITE_IMAGE_OFFSET, index + (ANIM_DIGIT_0 + 1));
    SetControlVisibility(SECOND_DIGIT(scene, row), 0);
  } else {
    SetControlVisibility(first, 1);
    int x = offset + 84;
    FIRST_X(scene, row) = x;
    SetSpriteAnimationIndex(first + SPRITE_IMAGE_OFFSET, (index + 1) / 10 + ANIM_DIGIT_0);
    SetControlVisibility(SECOND_DIGIT(scene, row), 1);
    SECOND_X(scene, row) = x + 4;
    SetSpriteAnimationIndex(SECOND_DIGIT(scene, row) + SPRITE_IMAGE_OFFSET, (index + 1) % 10 + ANIM_DIGIT_0);
  }
}
