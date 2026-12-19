/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DropShipSprite ov016_021e2d30_usa_AnimateSceneWidgetExit
#define PushShownMotionKeyframe target_0200d75c
#define __dynamic_cast target_020b6384
#define gTypeInfoCDisplayObject target_020c0544
#define ClearMotion target_0200d814
#define PushAnimationKeyframe target_0200d7bc
/* NAMES END */
#include "wwdiy/ship_screen.h"
typedef unsigned char u8;
/* The type descriptors __dynamic_cast converts between: gTypeInfoCSprite is
 * probably the sprite class (CSprite). */
extern "C" {
extern u8 gTypeInfoCDisplayObject[], target_020c0588[];
ShipSprite *__dynamic_cast(ShipSprite *, u8 *, u8 *, int);
void ClearMotion(u8 *), PushShownMotionKeyframe(u8 *, int, int, int, int, int),
    PushAnimationKeyframe(u8 *, int, int, int, int, int, int, int);
}

/* Drops a sprite through the screens: it starts at (128, 120), or 192
 * higher when it is on the main engine (probably the upper screen), and
 * falls 238 pixels in 30 frames; a main-engine sprite gets a last keyframe
 * with value 244 (probably a sound). */
extern "C" void DropShipSprite(ShipScreen *, ShipSprite *widget) {
  ShipSprite *sprite = widget;
  if (sprite)
    sprite = __dynamic_cast(sprite, gTypeInfoCDisplayObject, target_020c0588, -1);
  bool upper = sprite && (sprite->target & GRAPHICS_MAIN_ENGINE);
  short y = (upper ? -192 : 0) + 120;
  short end = y + 238;
  widget->x = 0;
  widget->y = 0;
  widget->motionX = 128;
  widget->motionY = y;
  ClearMotion(widget->motion);
  PushShownMotionKeyframe(widget->motion, 0, -1, 128, y, 1);
  PushShownMotionKeyframe(widget->motion, 0, -1, 128, y, 1);
  PushShownMotionKeyframe(widget->motion, 30, -1, 128, end, 0);
  if (upper)
    PushAnimationKeyframe(widget->motion, 31, -1, 128, end, 0, 1, 244);
  else
    PushShownMotionKeyframe(widget->motion, 31, -1, 128, end, 0);
}
