/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SeekControlAnimationToEnd main_0200e360_usa_dispatch_events
#define SeekKeyframeToEnd target_0200d3d8
#define PlaySoundEffect target_02005ba4
/* NAMES END */
#include "wwdiy/display.h"
#include "wwdiy/widget.h"

struct Receiver {};
typedef void (Receiver::*Callback)(void *);
/* Calls callback `slot` of `object` on its receiver, with the object. */
#define CALL(object, slot) \
  (((Receiver *)(object)->receiver)->*(*(Callback *)&(object)->slot))(object)
#define IS_SET(object, slot) (*(Callback *)&(object)->slot)

extern "C" void SeekKeyframeToEnd(WidgetMotion *), PlaySoundEffect(void *, short);

/* Moves the object's motion straight to the end it plays towards, then
 * runs the callbacks of what it passed: callbackA4 once for each event
 * keyframe, callbackAC when a reverse motion reached its start, and `done`
 * when a forward motion reached its end. Nothing without keyframes; no
 * callbacks without a receiver. */
extern "C" void SeekControlAnimationToEnd(DisplayObject *object) {
  if (!object->keyframeCount)
    return;
  SeekKeyframeToEnd(WIDGET_MOTION(object));
  if (!object->receiver)
    return;
  if (IS_SET(object, callbackA4))
    for (int i = 0; i < WIDGET_MOTION(object)->events; ++i)
      CALL(object, callbackA4);
  if (IS_SET(object, callbackAC) && WIDGET_MOTION(object)->state.atStart)
    CALL(object, callbackAC);
  if (IS_SET(object, done) && WIDGET_MOTION(object)->state.atEnd)
    CALL(object, done);
}
