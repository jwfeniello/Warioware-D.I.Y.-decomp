/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSlideOutLeftAndPark main_0200f7c8_usa_m2c
#define SetSlideInFromTop main_0200f5a4_usa_m2c
#define IteratorNotEqual_0200ffa0 main_0200ffa0_usa_m2c
#define SetSlideInFromRight main_0200f5e0_usa_m2c
#define SetSlideOutRightAndPark main_0200f790_usa_m2c
#define ComparePriorityGreater main_02010044_usa_m2c
#define SetDisplayObjectParent main_0200fd44_usa_m2c
#define SetSlideInFromBottom main_0200f610_usa_m2c
#define SetSlideOutLeft main_0200f580_usa_m2c
#define SetSlideInFromBottomLeft main_0200f640_usa_m2c
#define SetSlideInFromLeft main_0200f67c_usa_m2c
#define JumpMotionToEnd target_0200d49c
#define SetSlideOutMotion target_0200f3f0
#define SetSlideOutAndParkMotion target_0200f6b4
#define GetDisplayObjectX target_0200eed4
#define GetDisplayObjectY target_0200eeec
/* NAMES END */
#include "wwdiy/display.h"

void JumpMotionToEnd();
void SetSlideOutMotion();                  /* (object, x0, y0, x1, y1) */
void SetSlideOutAndParkMotion();       /* the same, and moved far down at the end */
int GetDisplayObjectX();                        /* x + motionX */
int GetDisplayObjectY();

/* Builders of slide motions. Each gives the object a motion from its place to
 * `distance` pixels away in one direction, set to run backwards: the object
 * stays at its place until the motion is played forwards, and then slides
 * out. The ones that call JumpMotionToEnd start at the other end, so the
 * object slides in when the motion is played backwards. */

/* Slide out to the left; the object ends far below the screen. */
void SetSlideOutLeftAndPark(DisplayObject *object, int distance) {
    SetSlideOutAndParkMotion(object, 0, 0, (short)(0 - distance), 0);
}

/* Slide in from the top. */
void SetSlideInFromTop(DisplayObject *object, int distance) {
    SetSlideOutMotion(object, 0, 0, 0, (int)(short)(0 - distance));
    JumpMotionToEnd(object->motion);
}

/* a != b for two reverse iterators over a container's children. */
unsigned int IteratorNotEqual_0200ffa0(DisplayReverseIterator *a, DisplayReverseIterator *b) {
    if (a->current != b->current) {
        return 1;
    }
    return 0;
}

/* Slide in from the right. */
void SetSlideInFromRight(DisplayObject *object, short distance) {
    SetSlideOutMotion(object, 0, 0, distance, 0);
    JumpMotionToEnd(object->motion);
}

/* Slide out to the right; the object ends far below the screen. */
void SetSlideOutRightAndPark(DisplayObject *object, short distance) {
    SetSlideOutAndParkMotion(object, 0, 0, distance, 0);
}

/* The order of a sorted container's children: from the highest `order` to the
 * lowest. */
int ComparePriorityGreater(DisplayObject *a, DisplayObject *b) {
    if (a->order > b->order) {
        return 1;
    }
    return 0;
}

/* Attaches an object to `parent`, or detaches it when that is null, without
 * moving it: its position becomes relative to the parent, or to the screen
 * again. Nothing happens when it is attached already (or not attached). */
void SetDisplayObjectParent(DisplayObject *object, DisplayContainer *parent) {
    DisplayContainer *current;

    current = object->parent;
    if (parent != 0) {
        if (current != 0) {
            return;
        }
        object->x = object->x + (short)(0 - GetDisplayObjectX(parent));
        object->y = object->y + (short)(0 - GetDisplayObjectY(parent));
        object->parent = parent;
        return;
    }
    if (current == 0) {
        return;
    }
    /* The first call gets the parent in the register it is already in. */
    object->x = object->x + GetDisplayObjectX();
    object->y = object->y + GetDisplayObjectY(object->parent);
    object->parent = 0;
}

/* Slide in from below. */
void SetSlideInFromBottom(DisplayObject *object, int distance) {
    SetSlideOutMotion(object, 0, 0, 0, distance);
    JumpMotionToEnd(object->motion);
}

/* Slide out to the left. */
void SetSlideOutLeft(DisplayObject *object, int distance) {
    SetSlideOutMotion(object, 0, 0, (short)(0 - distance), 0);
}

/* Slide in from the bottom left. */
void SetSlideInFromBottomLeft(DisplayObject *object, int distance) {
    SetSlideOutMotion(object, 0, 0, (short)(0 - distance), distance);
    JumpMotionToEnd(object->motion);
}

/* Slide in from the left. */
void SetSlideInFromLeft(DisplayObject *object, int distance) {
    SetSlideOutMotion(object, 0, 0, (short)(0 - distance), 0);
    JumpMotionToEnd(object->motion);
}
