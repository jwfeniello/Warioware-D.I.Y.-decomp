/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RunMotionCallbacks main_0200e854_usa_dispatch_events
#define PlaySoundEffect target_02005ba4
#define SeekKeyframeToEnd target_0200d3d8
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

/* Runs the callbacks of what the object's motion passed in its last step
 * (as SeekControlAnimationToEnd, without moving it), then plays the sound
 * of a keyframe it reached on the object's sound handle. Nothing without a
 * receiver or keyframes. */
extern "C" void RunMotionCallbacks(DisplayObject *object) {
  if (!object->receiver || !object->keyframeCount)
    return;
  if (IS_SET(object, callbackA4))
    for (int i = 0; i < WIDGET_MOTION(object)->events; ++i)
      CALL(object, callbackA4);
  if (IS_SET(object, callbackAC) && WIDGET_MOTION(object)->state.atStart)
    CALL(object, callbackAC);
  if (IS_SET(object, done) && WIDGET_MOTION(object)->state.atEnd)
    CALL(object, done);
  short sound = WIDGET_MOTION(object)->sound;
  if (sound != -1)
    PlaySoundEffect(object->sound, sound);
}
