#include "wwdiy/display.h"
#include "wwdiy/system.h"
extern "C" {
TouchSample *GetTouchHistoryEntry(TouchInput *, int);
}

/* CDisplayObject's slot 12: as TOUCHED for the touch history entry
 * `index` instead of the newest sample: whether the pen was down there
 * and CONTAINS that position. */
extern "C" int IsTouchHistoryOnDisplayObject(DisplayObject *object, int index) {
  if (!(GetTouchHistoryEntry(&gTouchInput, index)->down != 0 ? 1 : 0))
    return 0;
  short y = object->screenY;
  y = GetTouchHistoryEntry(&gTouchInput, index)->y - y;
  short x = object->screenX;
  x = GetTouchHistoryEntry(&gTouchInput, index)->x - x;
  return DISPLAY_VIRTUAL(object)->Contains(x, y);
}
