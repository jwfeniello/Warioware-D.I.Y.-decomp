/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsTouchOnDisplayObject main_0200e208_usa_m2cvirtual
#define GetTouchOffsetX target_0200e268
#define GetTouchOffsetY target_0200e290
#define GetTouchPosition target_020059b4
#define gTouchInput target_020c97d8
/* NAMES END */
#include "wwdiy/display.h"
#include "wwdiy/system.h"

extern "C" int GetTouchOffsetX(...);
extern "C" int GetTouchOffsetY(...);
extern "C" TouchSample * GetTouchPosition(...);

/* Byte 4 of a touch sample: nonzero while the pen is down. */
#define TOUCH_DOWN(sample) (*(unsigned short *)(sample)->rest)

/* CDisplayObject's TOUCHED (vtable slot 11): whether the pen is down on
 * the object, by CONTAINS with the newest touch position relative to the
 * screen position (GetTouchOffsetX/Y). */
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
    x = GetTouchOffsetX(object);
    return DISPLAY_VIRTUAL(object)->Contains(x, GetTouchOffsetY(object));
}
