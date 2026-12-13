/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsTouchHistoryOnDisplayObject main_0200e2b8_usa_HitTestTouchPoint
#define GetTouchHistoryEntry target_02005950
#define gTouchInput target_020c97d8
/* NAMES END */
#include "wwdiy/display.h"
#include "wwdiy/system.h"
extern "C" {
TouchSample *GetTouchHistoryEntry(TouchInput *, int);
}

/* Byte 4 of a touch sample: nonzero while the pen is down. */
#define TOUCH_DOWN(sample) (*(unsigned short *)(sample)->rest)

/* CDisplayObject's slot 12: as TOUCHED for the touch history entry
 * `index` instead of the newest sample: whether the pen was down there
 * and CONTAINS that position. */
extern "C" int IsTouchHistoryOnDisplayObject(DisplayObject *object, int index) {
  if (!(TOUCH_DOWN(GetTouchHistoryEntry(&gTouchInput, index)) != 0 ? 1 : 0))
    return 0;
  short y = object->screenY;
  y = GetTouchHistoryEntry(&gTouchInput, index)->y - y;
  short x = object->screenX;
  x = GetTouchHistoryEntry(&gTouchInput, index)->x - x;
  return DISPLAY_VIRTUAL(object)->Contains(x, y);
}
