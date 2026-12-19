/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsTouchOnDisplayObject main_0200e208_usa_m2cvirtual
#define GetTouchXOnDisplayObject target_0200e268
#define GetTouchYOnDisplayObject target_0200e290
#define GetTouchPosition target_020059b4
#define gTouchInput target_020c97d8
/* NAMES END */
#include "wwdiy/display.h"
#include "wwdiy/system.h"

extern "C" int GetTouchXOnDisplayObject(...);
extern "C" int GetTouchYOnDisplayObject(...);
extern "C" TouchSample * GetTouchPosition(...);

/* Byte 4 of a touch sample: nonzero while the pen is down. */
#define TOUCH_DOWN(sample) (*(unsigned short *)(sample)->rest)

/* CDisplayObject's TOUCHED (vtable slot 11): whether the pen is down on
 * the object, by CONTAINS with the newest touch position relative to the
 * screen position (GetTouchXOnDisplayObject/Y). */
extern "C" int IsTouchOnDisplayObject(DisplayObject *object) {
    int x;
    int down;

    if (TOUCH_DOWN(GetTouchPosition(&gTouchInput)) != 0) {
        down = 1;
    } else {
        down = 0;
    }
    if (down == 0) {
        return 0;
    }
    x = GetTouchXOnDisplayObject(object);
    return DISPLAY_VIRTUAL(object)->Contains(x, GetTouchYOnDisplayObject(object));
}
