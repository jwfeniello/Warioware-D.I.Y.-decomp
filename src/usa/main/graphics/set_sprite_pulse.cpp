#include "wwdiy/display.h"
#include "wwdiy/widget.h"
typedef unsigned char u8;
class Receiver;
typedef void (Receiver::*Callback)();
/* OAM attribute 2 as bit fields (DisplaySpriteControl.attributes). */
struct OamAttribute2 {
  unsigned short character : 10, priority : 2, palette : 4;
};
extern "C" {
/* The typeinfo objects of CDisplayObject and CSprite (__dynamic_cast). */
extern char gTypeInfoCDisplayObject[], gTypeInfoCSprite[];
/* data_020c050c: the callback table's entry 0, CastAndDispatchObject
 * (DISPLAY_RADIO_CAST_DISPATCH); gNoCallback the empty callback. */
extern Callback gRadioButtonHandlers, gNoCallback;
DisplaySpriteControl *__dynamic_cast(void *, void *, void *, int);
void UpdateSpriteImageMatrix(SpriteImage *);
}

/* Gives a sprite (nothing for other objects) the OAM priority `priority`
 * and starts or stops its pulse: with `enable` the image becomes affine
 * and the `step` callback CastAndDispatchObject scales it up and down by
 * the timer, which restarts at 0; without, the image is no longer affine
 * and the step callback is cleared. */
extern "C" void SetSpritePulse(DisplayObject *object, int enable,
                                        int priority) {
  DisplaySpriteControl *sprite = (DisplaySpriteControl *)object;
  if (sprite)
    sprite = __dynamic_cast(sprite, gTypeInfoCDisplayObject, gTypeInfoCSprite, -1);
  if (!sprite)
    return;
  ((OamAttribute2 *)&sprite->attributes)->priority = (u8)priority;
  if (enable) {
    SPRITE_IMAGE(sprite)->affine = 1;
    UpdateSpriteImageMatrix(SPRITE_IMAGE(sprite));
    sprite->object.timer = 0;
    *(Callback *)&sprite->object.step = gRadioButtonHandlers;
  } else {
    SPRITE_IMAGE(sprite)->affine = 0;
    *(Callback *)&sprite->object.step = gNoCallback;
  }
}
