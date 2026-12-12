/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartWidgetSwapMotion ov020_021e4624_usa_cache_types
#define StartWidgetMotionDefault target_0200d75c_a6
#define ClampKeyboardValues target_0203d36c_a3
#define PushAnimationKeyframe target_0200d7bc_a8
#define UpdateAnimationTimer target_0200d814_a1
#define SetControlVisibility target_0200ea20_a2
#define RandomRangeInclusive_01ff80b4 target_01ff80b4_a3
#define StartWidgetMotion target_0200d78c_a7
/* NAMES END */
#include "wwdiy/microgame_play.h"

extern int RandomRangeInclusive_01ff80b4(RandomState *, int, int);
/* Motion keyframes: (motion, time, -1, x, y, ...). */
extern void StartWidgetMotionDefault(void *motion, unsigned short time, short, short x, short y, unsigned char);
extern void StartWidgetMotion(void *motion, unsigned short time, short, short x, short y, unsigned char, unsigned char);
extern void PushAnimationKeyframe(void *motion, unsigned short time, short, short x, short y, unsigned char,
                                  unsigned char, short);
extern void UpdateAnimationTimer(void *motion);
extern void SetControlVisibility(PlayWidget *, int);
extern void ClampKeyboardValues(PlayWidget *, unsigned, int);

/* The x range of the two widgets, and their y keyframes: the first stays
 * at FALL_START_Y and then falls to FALL_END_Y, the second comes down from
 * ENTER_START_Y to ENTER_END_Y. */
#define MOTION_X_MIN 0x68
#define MOTION_X_MAX 0x98
#define FALL_START_Y (-0x10)
#define FALL_END_Y 0x1A0
#define ENTER_START_Y (-0x110)
#define ENTER_END_Y 0xA0

/* Moves two widgets at the same random x (104-152): `leaving` waits at
 * y -16 until holdTime and falls off the bottom by endTime; `entering`
 * waits at y -272 and comes down to y 160 by endTime. Both get
 * ClampKeyboardValues(widget, value, 0) and are shown first. Called by the
 * scene's init (021df314); `scene` is not used. */
void StartWidgetSwapMotion(MicrogamePlay *scene, PlayWidget *leaving, PlayWidget *entering,
                             unsigned short value, unsigned short holdTime, unsigned short endTime)
{
  short random;
  short x;

  random = RandomRangeInclusive_01ff80b4(&gRandom, MOTION_X_MIN, MOTION_X_MAX);
  ClampKeyboardValues(leaving, value, 0);
  SetControlVisibility(leaving, 1);
  UpdateAnimationTimer(leaving->motion);
  x = random;
  StartWidgetMotionDefault(leaving->motion, 0, -1, x, FALL_START_Y, 0);
  PushAnimationKeyframe(leaving->motion, holdTime, -1, x, FALL_START_Y, 1, 1, 0x21);
  PushAnimationKeyframe(leaving->motion, endTime, -1, x, FALL_END_Y, 0, 0, 0x22);
  ClampKeyboardValues(entering, value, 0);
  SetControlVisibility(entering, 1);
  UpdateAnimationTimer(entering->motion);
  StartWidgetMotionDefault(entering->motion, 0, -1, x, ENTER_START_Y, 0);
  StartWidgetMotionDefault(entering->motion, holdTime, -1, x, ENTER_START_Y, 1);
  StartWidgetMotion(entering->motion, endTime, -1, x, ENTER_END_Y, 0, 0);
}
