#include "wwdiy/system_small.h"

TouchSample *GetTouchHistoryEntry(TouchInput *touch, int age);

/* Whether the pen was lifted in the sample `age` samples ago: down in the one
 * before it, up in it. */
int WasTouchReleasedAt(TouchInput *touch, int age)
{
  return GetTouchHistoryEntry(touch, age + 1)->down != 0 &&
         GetTouchHistoryEntry(touch, age)->down == 0;
}

/* The current touch: the played-back one while a recording plays, else the
 * newest filtered sample. Callers read x, y and "down" from it. */
TouchSample *GetTouchPosition(TouchInput *touch)
{
  if (touch->playing == 1)
    return GetTouchHistoryEntry(touch, 0);
  else
    return &touch->latest;
}

/* Whether the pen went down in the sample `age` samples ago. */
int WasTouchPressedAt(TouchInput *touch, int age)
{
  return GetTouchHistoryEntry(touch, age + 1)->down == 0 &&
         GetTouchHistoryEntry(touch, age)->down != 0;
}
