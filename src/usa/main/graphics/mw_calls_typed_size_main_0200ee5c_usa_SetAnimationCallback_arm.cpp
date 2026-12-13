/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlayMotionWithCallback main_0200ee5c_usa_SetAnimationCallback
#define SetMotionReverse target_0200ee2c
/* NAMES END */
#include "wwdiy/display.h"
class Receiver;
typedef void (Receiver::*Callback)(DisplayObject *);
/* 0x0200ee2c: sets the motion's direction (MotionControl.reverse) and
 * runs the callback of that end at once if the motion is already there. */
extern "C" void SetMotionReverse(DisplayObject *, int reverse);

/* Plays the object's motion backwards (`reverse` nonzero) with `callback`
 * as callbackAC, called on reaching the start, or forwards with it as
 * `done`, called on reaching the end. */
extern "C" void PlayMotionWithCallback(DisplayObject *object, int reverse,
                                     Callback callback) {
  if (reverse)
    *(Callback *)&object->callbackAC = callback;
  else
    *(Callback *)&object->done = callback;
  SetMotionReverse(object, reverse);
}
