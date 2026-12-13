/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DisplayObjectContains main_0200e078_usa_scene_pairs
#define _s32_div_f target_020b3f68
/* NAMES END */
#include "wwdiy/display.h"
#include "wwdiy/widget.h"

/* The runtime's division. */
int _s32_div_f(int, int);

/* The touch size as unsigned halfwords: the code loads it with ldrh, and
 * the signed fields load differently. */
#define HALF_WIDTH(object) (*(unsigned short *)&(object)->touchWidth)
#define HALF_HEIGHT(object) (*(unsigned short *)&(object)->touchHeight)

/* CDisplayObject's CONTAINS (vtable slot 10): whether point (x, y),
 * relative to the screen position, is inside the touch shape (enum
 * WidgetTouchShape) of half width touchWidth and half height touchHeight.
 * The ellipses compare (x / w)^2 + (y / h)^2 with 1.0 in 20.12; the first
 * one uses pixel centres (2x + 1) against the full size. */
int DisplayObjectContains(DisplayObject *object, int x, int y) {
    int centreX;
    int centreY;
    int termX;
    int termY;
    int inside;
    unsigned short width;
    unsigned short height;

    switch ((unsigned int) WIDGET_TOUCH_BITS(object)->shape) {
    case TOUCH_NONE:
        return 0;
    case TOUCH_RECT:
        width = HALF_WIDTH(object);
        if (x < (int) (0 - width)) {
            return 0;
        }
        if (x >= (int) width) {
            return 0;
        }
        height = HALF_HEIGHT(object);
        if (y < (int) (0 - height)) {
            return 0;
        }
        if (y >= (int) height) {
            return 0;
        }
        break;
    case TOUCH_ELLIPSE:
        centreX = (x * 2) + 1;
        width = HALF_WIDTH(object);
        height = HALF_HEIGHT(object);
        centreY = (y * 2) + 1;
        termX = _s32_div_f(_s32_div_f(centreX * (centreX << 0xC), (int) width), (int) width);
        termY = _s32_div_f(_s32_div_f(centreY * (centreY << 0xC), (int) height), (int) height);
        if ((int) (termX / 4 + termY / 4) <= 0x1000) {
            inside = 1;
        } else {
            inside = 0;
        }
        return inside;
    case TOUCH_RECT_INCLUSIVE:
        width = HALF_WIDTH(object);
        if (x < (int) (0 - width)) {
            return 0;
        }
        if (x > (int) width) {
            return 0;
        }
        height = HALF_HEIGHT(object);
        if (y < (int) (0 - height)) {
            return 0;
        }
        if (y > (int) height) {
            return 0;
        }
        break;
    case TOUCH_ELLIPSE_INCLUSIVE:
        height = HALF_HEIGHT(object);
        width = HALF_WIDTH(object);
        termX = _s32_div_f(_s32_div_f(x * (x << 0xC), (int) width), (int) width);
        if ((int) (termX + _s32_div_f(_s32_div_f(y * (y << 0xC), (int) height), (int) height)) <= 0x1000) {
            inside = 1;
        } else {
            inside = 0;
        }
        return inside;
    default:
        break;
    }
    return 1;
}
