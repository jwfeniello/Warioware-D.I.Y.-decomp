/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NotifyMotionAtEnd main_0200e9b4_usa_NotifyAnimationEnd
/* NAMES END */
#include "wwdiy/display.h"
#include "wwdiy/widget.h"
class Receiver;
typedef void (Receiver::*Callback)(DisplayObject *);

/* The keyframe vector, with an accessor for the last keyframe: indexing
 * it in place compiles differently. */
struct Track {
  MotionKeyframe *keys;
  int count;
  MotionKeyframe &Last() { return keys[count - 1]; }
};

/* Calls `done` when the object has keyframes and its motion is at or past
 * the last one: what a forward motion calls on reaching its end. */
extern "C" void NotifyMotionAtEnd(DisplayObject *object) {
  Receiver *receiver = (Receiver *)object->receiver;
  if (!receiver)
    return;
  if (!*(Callback *)&object->done)
    return;
  int count = object->keyframeCount;
  if (!count)
    return;
  Track *track = (Track *)&WIDGET_MOTION(object)->keyframes;
  if (WIDGET_MOTION(object)->time < (track->Last().time << 12))
    return;
  (receiver->*(*(Callback *)&object->done))(object);
}
