/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WasTouchReleasedAt main_02005a2c_usa_typed
#define GetTouchPosition main_020059b4_usa_typed
#define WasTouchPressedAt main_020059e8_usa_typed
#define GetTouchHistoryEntry target_02005950
/* NAMES END */
#include "wwdiy/system_small.h"

TouchSample *GetTouchHistoryEntry(TouchInput *touch, int age);

/* TouchSample.rest[0..1]: nonzero while the pen is down. */
#define PEN_DOWN(sample) (*(unsigned short *)(sample)->rest)

/* Whether the pen was lifted in the sample `age` samples ago: down in the one
 * before it, up in it. */
int WasTouchReleasedAt(TouchInput *touch, int age)
{
  return PEN_DOWN(GetTouchHistoryEntry(touch, age + 1)) != 0 &&
         PEN_DOWN(GetTouchHistoryEntry(touch, age)) == 0;
}

/* The current touch: the played-back one while a recording plays, else the
 * newest filtered sample. Callers read x, y and "down" from it. */
TouchSample *GetTouchPosition(TouchInput *touch)
{
  if (touch->playing == 1)
    return GetTouchHistoryEntry(touch, 0);
  else
    return &TOUCH_STATE(touch)->latest;
}

/* Whether the pen went down in the sample `age` samples ago. */
int WasTouchPressedAt(TouchInput *touch, int age)
{
  return PEN_DOWN(GetTouchHistoryEntry(touch, age + 1)) == 0 &&
         PEN_DOWN(GetTouchHistoryEntry(touch, age)) != 0;
}
