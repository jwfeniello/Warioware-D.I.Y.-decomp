/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MoveMotionIntoPosition main_0200ee98_usa_typed
#define SetSlideOutDown main_0200f53c_usa_typed
#define SetSlideOutDownAndPark main_0200f7ac_usa_typed
#define MovePositionIntoMotion main_0200ef04_usa_typed
#define PushAnimationChangeKeyframe main_0200d730_usa_typed
#define GetDisplayObjectX target_0200eed4
#define GetDisplayObjectY target_0200eeec
#define ClearMotion target_0200d814
#define SetMotionOffset target_0200e560
#define PushAnimationKeyframe target_0200d7bc
#define SetSlideOutMotion target_0200f3f0
#define SetSlideOutAndParkMotion target_0200f6b4
/* NAMES END */
#include "wwdiy/display.h"
#include "wwdiy/widget.h"

short GetDisplayObjectX(DisplayObject *object);
short GetDisplayObjectY(DisplayObject *object);
void PushAnimationKeyframe(WidgetMotion *motion, int time, int animation, int x, int y, int curve,
                           int flags, int sound);
void ClearMotion(WidgetMotion *motion);
void SetMotionOffset(DisplayObject *object, int x, int y);
void SetSlideOutMotion(DisplayObject *object, int fromX, int fromY, int toX, int toY);
void SetSlideOutAndParkMotion(DisplayObject *object, int fromX, int fromY, int toX, int toY);

/* Takes the motion's offset into the object's own position and removes the
 * motion: the object stays where it is seen. */
void MoveMotionIntoPosition(DisplayObject *object) {
    short y = GetDisplayObjectY(object);

    object->x = GetDisplayObjectX(object);
    object->y = y;
    SetMotionOffset(object, 0, 0);
    ClearMotion(WIDGET_MOTION(object));
}

/* Gives the object a motion that slides it `distance` pixels down, where it
 * disappears. It waits until the motion is played. */
void SetSlideOutDown(DisplayObject *object, int distance) {
    SetSlideOutMotion(object, 0, 0, 0, distance);
}

/* The same, with the object kept off the screen afterwards. */
void SetSlideOutDownAndPark(DisplayObject *object, int distance) {
    SetSlideOutAndParkMotion(object, 0, 0, 0, distance);
}

/* The other way round: puts the whole position into the motion's offset and
 * (0, 0) into the object's own, without moving it on the screen. */
void MovePositionIntoMotion(DisplayObject *object) {
    short x = GetDisplayObjectX(object);
    short y = GetDisplayObjectY(object);

    SetMotionOffset(object, x, y);
    object->x = 0;
    object->y = 0;
    ClearMotion(WIDGET_MOTION(object));
}

/* Adds a keyframe that shows the sprite in place with cell animation
 * `animation` from frame `time` on, without a sound. */
void PushAnimationChangeKeyframe(WidgetMotion *motion, int time, int animation) {
    PushAnimationKeyframe(motion, time, animation, 0, 0, MOTION_CURVE_HOLD, MOTION_KEY_SHOWN, -1);
}
