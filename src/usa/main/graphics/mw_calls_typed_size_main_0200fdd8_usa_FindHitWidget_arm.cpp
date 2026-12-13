/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FindHitWidget main_0200fdd8_usa_FindHitWidget
/* NAMES END */
#include "wwdiy/display.h"

/* CDisplayObject's FIND_HIT (vtable slot 15): the object itself when it
 * can take touches (a receiver, visible and shown, not locked, not
 * passTouch) and CONTAINS the screen point (x, y); otherwise 0. */
extern "C" DisplayObject *FindHitWidget(DisplayObject *object, short x, short y) {
  if (!object->receiver)
    return 0;
  if (!object->flags.visible || !object->motionFlags.shown)
    return 0;
  if (object->flags.locked || object->motionFlags.locked)
    return 0;
  if (object->flags.passTouch)
    return 0;
  return DISPLAY_VIRTUAL(object)->Contains((short)(x - object->screenX), (short)(y - object->screenY)) ? object : 0;
}
