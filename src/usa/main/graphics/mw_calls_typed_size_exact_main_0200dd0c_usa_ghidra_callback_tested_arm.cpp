/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetDisplayObject main_0200dd0c_usa_ghidra_callback
#define InitAnimationTrack target_0200cd1c
#define SetControlVisibility target_0200ea20
/* NAMES END */
#include "wwdiy/display.h"
#include "wwdiy/widget.h"

class CallbackOwner;
typedef void (CallbackOwner::*Callback)();
/* A callback slot cleared as a C++ member function pointer. */
#define CLEAR_CALLBACK(object, slot) (*(Callback *)&(object)->slot = 0)

extern "C" void InitAnimationTrack(...);
extern "C" void SetControlVisibility(...);

/* CDisplayObject's RESET (vtable slot 2; the constructor calls it): no
 * layout record or parent, position, order and touch area 0, a
 * rectangular touch shape, visible, running and enabled, the touch state
 * cleared, hold repeat after 30 frames then every 15, no callbacks, running
 * on itself, id 0, and a fresh motion. */
extern "C" void ResetDisplayObject(DisplayObject *object)
{
  object->layout = 0;
  object->parent = 0;
  object->timer = 0;
  object->screenX = 0;
  object->screenY = 0;
  object->x = 0;
  object->y = 0;
  object->order = 0;
  object->touchWidth = 0;
  object->touchHeight = 0;
  WIDGET_TOUCH_BITS(object)->shape = TOUCH_RECT;
  object->touchIndex = 0;
  object->repeatTimer = 0;
  SetControlVisibility(object, 1);
  object->flags.running = 1;
  object->flags.enabled = 1;
  object->flags.passTouch = 0;
  object->flags.locked = 0;
  object->flags21.blocksTouch = 0;
  object->flags21.bit1 = 0;
  object->flags21.touchPending = 0;
  object->flags21.bit3 = 0;
  object->flags21.inside = 0;
  object->flags21.touching = 0;
  object->flags21.held = 0;
  object->repeatDelay = TOUCH_REPEAT_DELAY;
  object->repeatInterval = TOUCH_REPEAT_INTERVAL;
  object->pressScreenX = 0;
  object->pressScreenY = 0;
  object->pressTouchX = 0;
  object->pressTouchY = 0;
  object->receiver = object;
  CLEAR_CALLBACK(object, step);
  CLEAR_CALLBACK(object, callback64);
  CLEAR_CALLBACK(object, press);
  CLEAR_CALLBACK(object, release);
  CLEAR_CALLBACK(object, leave);
  CLEAR_CALLBACK(object, callback84);
  CLEAR_CALLBACK(object, hold8C);
  CLEAR_CALLBACK(object, hold94);
  CLEAR_CALLBACK(object, callback9C);
  CLEAR_CALLBACK(object, callbackA4);
  CLEAR_CALLBACK(object, done);
  CLEAR_CALLBACK(object, callbackAC);
  object->id = 0;
  InitAnimationTrack(object->motion);
}
