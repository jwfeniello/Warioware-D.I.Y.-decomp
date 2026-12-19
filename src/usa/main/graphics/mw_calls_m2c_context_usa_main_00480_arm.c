/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScrollBg0sWithObject main_0200fc40_usa_context
#define ScrollMainBg0WithObject main_0200fb70_usa_context
#define ScrollSubBg1WithObject main_0200fbd8_usa_context
#define ScrollMainBg2WithObject main_0200fba4_usa_context
#define ScrollSubBg2WithObject main_0200fc0c_usa_context
#define gScreens target_020c94f4
/* NAMES END */
#include "wwdiy/display.h"
#include "wwdiy/system.h"

/* Callbacks (DisplayObject.step) that scroll a background with a display
 * object, so that the picture on it moves as the object does. The receiver,
 * the first argument, is not used. */
#define SETTINGS ((DisplaySettings *)&gScreens)
#define SCROLL_X(object) (0 - ((object)->x + (object)->motionX))
#define SCROLL_Y(object) (0 - ((object)->y + (object)->motionY))

/* BG0 of both screens. */
void ScrollBg0sWithObject(void *receiver, DisplayObject *object) {
    SETTINGS->main.scroll[0][0] = SCROLL_X(object);
    SETTINGS->main.scroll[0][1] = SCROLL_Y(object);
    SETTINGS->sub.scroll[0][0] = SCROLL_X(object);
    SETTINGS->sub.scroll[0][1] = SCROLL_Y(object);
}

/* Main BG0. */
void ScrollMainBg0WithObject(void *receiver, DisplayObject *object) {
    SETTINGS->main.scroll[0][0] = SCROLL_X(object);
    SETTINGS->main.scroll[0][1] = SCROLL_Y(object);
}

/* Sub BG1. */
void ScrollSubBg1WithObject(void *receiver, DisplayObject *object) {
    SETTINGS->sub.scroll[1][0] = SCROLL_X(object);
    SETTINGS->sub.scroll[1][1] = SCROLL_Y(object);
}

/* Main BG2. */
void ScrollMainBg2WithObject(void *receiver, DisplayObject *object) {
    SETTINGS->main.scroll[2][0] = SCROLL_X(object);
    SETTINGS->main.scroll[2][1] = SCROLL_Y(object);
}

/* Sub BG2. */
void ScrollSubBg2WithObject(void *receiver, DisplayObject *object) {
    SETTINGS->sub.scroll[2][0] = SCROLL_X(object);
    SETTINGS->sub.scroll[2][1] = SCROLL_Y(object);
}
