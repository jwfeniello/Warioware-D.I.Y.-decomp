/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateWidgetAbsolutePosition main_0200dffc_usa_local
/* NAMES END */
#include "wwdiy/display.h"

/* CDisplayObject's LAYOUT (vtable slot 7): the screen position is the
 * parent's screen position (none at the top) plus x, y and the motion's
 * offset. */
void UpdateWidgetAbsolutePosition(DisplayObject *object) {
    int screenY;

    if (object->parent != 0) {
        object->screenX = (short) (object->motionX + (object->parent->object.screenX + object->x));
        screenY = object->motionY + (object->parent->object.screenY + object->y);
    } else {
        object->screenX = (short) (object->x + object->motionX);
        screenY = object->y + object->motionY;
    }
    object->screenY = screenY;
}
