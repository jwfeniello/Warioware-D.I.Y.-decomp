/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartWidgetMotionPath main_02037d88_usa_optimizer_match
#define StartWidgetMotion target_0200d78c_a7
#define Abs_020a7c48 target_020a7c48_a1
#define _s32_div_f target_020b3f68_a2
#define SetSpriteAnimationIndex target_0200aa2c_a2
#define UpdateAnimationTimer target_0200d814_a1
#define SetControlVisibility target_0200ea20_a2
/* NAMES END */
#include "wwdiy/scene.h"

extern int Abs_020a7c48(int);
/* The run-time library's signed division: the quotient in the low word.
 * Written as `/ 10`, the call compiles differently. */
extern unsigned long long _s32_div_f(int, int);
extern void SetSpriteAnimationIndex(unsigned char *image, short animation);
/* (motion, time, animation, x, y, ?, ?): adds a keyframe to a widget's
 * motion (PushAnimationKeyframe); the meaning of the last two is unknown. */
extern void StartWidgetMotion(unsigned char *motion, unsigned short time, short animation,
                              short x, short y, unsigned char, unsigned char);
extern void UpdateAnimationTimer(unsigned char *motion);
extern void SetControlVisibility(SceneSprite *, int);

/* Shows a sprite widget at the origin with `animation`, OAM priority 3, and
 * gives it a motion from (startX, startY): it waits 2 frames, moves
 * horizontally to endX (|startX - endX| / 10 frames), then vertically to
 * endY (|startY - endY| / 8 frames). */
void StartWidgetMotionPath(SceneSprite *sprite, short animation, short startX,
                                 short startY, short endX, short endY)
{
  int distance;
  int arrival;
  unsigned long long division;

  sprite->x = 0;
  sprite->y = 0;
  SetControlVisibility(sprite, 1);
  SetSpriteAnimationIndex(sprite->image, animation);
  sprite->attributes = (sprite->attributes & ~SCENE_SPRITE_PRIORITY_MASK) | (3 << SCENE_SPRITE_PRIORITY_SHIFT);
  UpdateAnimationTimer(sprite->motion);
  StartWidgetMotion(sprite->motion, 0, animation, startX, startY, 1, 1);
  StartWidgetMotion(sprite->motion, 2, animation, startX, startY, 1, 1);
  distance = Abs_020a7c48((int)startX - (int)endX);
  division = _s32_div_f(distance, 10);
  arrival = (int)division + 2;
  StartWidgetMotion(sprite->motion, arrival, animation, endX, startY, 4, 1);
  distance = Abs_020a7c48((int)startY - (int)endY);
  StartWidgetMotion(sprite->motion, arrival + distance / 8, animation, endX, endY, 0, 9);
}
