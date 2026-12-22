#include "wwdiy/display.h"
#include "wwdiy/decls/main_graphics.h"
class Receiver;
typedef void (Receiver::*Callback)(DisplayObject *);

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
